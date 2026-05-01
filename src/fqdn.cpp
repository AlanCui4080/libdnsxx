#include "fqdn.hpp"
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <stdexcept>

using namespace libdnsxx;

/**
 * @brief append dot-spilt domain name to out_ptr from wire format buffer
 * @return [out_ptr, name_ptr]
 * @return out_ptr: pointer to the byte after the ending dot in the out_buffer
 * @return name_ptr: pointer to the byte after the ending 0x00 tag in the message
 */
static std::pair<char*, const uint8_t*> _append_wire_format(
    char*          out_buffer,
    size_t         out_len,
    const uint8_t* message,
    const uint8_t* name_ptr,
    size_t         message_len,
    size_t         allow_compression_depth
)
{
    auto out_ptr = out_buffer;
    do
    {
        if (*name_ptr > 63)
        {
            if (!allow_compression_depth)
                throw std::runtime_error("not allowed compression");

            if ((*name_ptr & 0b11000000) != 0b11000000)
                throw std::logic_error("unsupported compression scheme or oversized label");

            auto compz_offset = *reinterpret_cast<const uint16_t*>(name_ptr);
            if constexpr (std::endian::native == std::endian::little)
            {
                compz_offset = std::byteswap(compz_offset) & 0b0011111111111111;
            }

            if (compz_offset >= message_len)
                throw std::runtime_error("compz_offset >= message_len");

            auto compz_ptr          = message + compz_offset;
            auto [buf_ptr, msg_ptr] = _append_wire_format(
                out_ptr,
                out_len - (out_ptr - out_buffer),
                message,
                compz_ptr,
                message_len,
                allow_compression_depth - 1
            );

            return { buf_ptr, name_ptr + 2 };
        }
        else
        {
            if (name_ptr + *name_ptr >= message + message_len) // wire format string overflow
                throw std::runtime_error("name_ptr + *name_ptr >= message + message_len");

            if (out_ptr + *name_ptr >= out_buffer + out_len) // output buffer overflow
                throw std::runtime_error("out_ptr + *name_ptr >= out_buffer + out_len");

            memcpy(out_ptr, reinterpret_cast<const char*>(name_ptr + 1), *name_ptr);

            out_ptr += *name_ptr;
            *out_ptr = '.';
            out_ptr++;

            name_ptr += *name_ptr + 1;
        }
    } while (*name_ptr > 0);

    return { out_ptr, name_ptr + 1 };
}

fqdn::fqdn(const uint8_t* message_inout, const uint8_t* name_ptr, size_t message_len)
{
    auto [buf_ptr, msg_ptr] =
        _append_wire_format(_name, 255, message_inout, name_ptr, message_len, 16);

    *buf_ptr = '\0';
    _endp    = msg_ptr;
}

const char* fqdn::c_str() const
{
    return _name;
}

const uint8_t* fqdn::end() const
{
    return _endp;
}
