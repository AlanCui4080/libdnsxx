#pragma once

#include "name.hpp"
#include "underlying.hpp"

namespace libdnsxx
{
    class question
    {
    private:
        name           _name;
        const uint8_t* _name_endp;

        dns_type  _type;
        dns_class _class;

    public:
        question() = delete;

        /**
         * @brief construct a question from buffer
         * @param message pointer to the begin of the message
         * @param name_ptr pointer to the begin of the question
         * @param message_len total length of the message
         */
        question(const uint8_t* message, const uint8_t* question_ptr, size_t message_len);

        ~question() = default;

        /**
         * @brief get the byte after the ending 0x00 tag in the question
         * @warning LIFE TIME IS AS SAME AS YOUR BUFFER PASSED INTO THE CONSTRUCTOR
         */
        const uint8_t* end() const;

        const name&      name() const;
        const dns_type&  type() const;
        const dns_class& class_() const;
    };
} // namespace libdnsxx
