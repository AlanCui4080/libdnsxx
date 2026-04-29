#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <sys/types.h>

namespace libdnsxx
{
    class fqdn
    {
    private:
        // the maxium length of wire format domain is 255
        char _name[256];

        const uint8_t* _endp;

    public:
        fqdn() = delete;

        /**
         * @brief construct a fqdn from buffer with wire formated name
         * @param message pointer to the begin of the message
         * @param name_ptr pointer to the begin of the name
         * @param message_len total length of the message
         */
        fqdn(const uint8_t* message, const uint8_t* name_ptr, size_t message_len);

        ~fqdn() = default;

        const char* c_str() const;

        /**
         * @brief get the byte after the ending 0x00 tag in the name
         * @warning LIFE TIME IS AS SAME AS YOUR BUFFER PASSED INTO THE CONSTRUCTOR
         */
        const uint8_t* end() const;
    };
} // namespace libdnsxx
