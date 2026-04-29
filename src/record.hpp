#pragma once

#include "fqdn.hpp"
#include "underlying.hpp"
#include <cstddef>
#include <cstdint>
#include <sys/types.h>

namespace libdnsxx
{
    class record
    {
    private:
        fqdn           _name;
        const uint8_t* _name_endp;

        dns_type  _type;
        dns_class _class;
        uint32_t  _ttl;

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
