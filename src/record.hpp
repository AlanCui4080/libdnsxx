#pragma once

#include "fqdn.hpp"
#include "underlying.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sys/types.h>
#include <variant>

namespace libdnsxx
{
    class record
    {
    public:
        using a    = std::array<uint8_t, 4>;
        using aaaa = std::array<uint8_t, 16>;

        struct soa
        {
            fqdn     _mname;
            fqdn     _rname;
            uint32_t _serial;
            uint32_t _refresh;
            uint32_t _retry;
            uint32_t _expire;
            uint32_t _minimum;

            soa(const uint8_t* message, const uint8_t* rdata_ptr, size_t message_len)
                : _mname(message, rdata_ptr, message_len)
                , _rname(message, _mname.end(), message_len) {

                };
        };
        // we don't really need to know what's inside other record, so just keep it
        using other = std::shared_ptr<uint8_t[]>;

    private:
        fqdn           _name;
        const uint8_t* _name_endp;

        dns_type                          _type;
        dns_class                         _class;
        uint32_t                          _ttl;
        uint16_t                          _rdlength;
        std::variant<a, aaaa, soa, other> _rdata;

    public:
        record() = delete;

        /**
         * @brief construct a record from buffer
         * @param message pointer to the begin of the message
         * @param name_ptr pointer to the begin of the record
         * @param message_len total length of the message
         */
        record(const uint8_t* message, const uint8_t* record_ptr, size_t message_len);

        ~record() = default;

        /**
         * @brief get the byte after the ending 0x00 tag in the record
         * @warning LIFE TIME IS AS SAME AS YOUR BUFFER PASSED INTO THE CONSTRUCTOR
         */
        const uint8_t* end() const;

        const fqdn&      name() const;
        const dns_type&  type() const;
        const dns_class& class_() const;
    };
} // namespace libdnsxx
