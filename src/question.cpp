#include "question.hpp"

using namespace libdnsxx;

question::question(const uint8_t* message, const uint8_t* question_ptr, size_t message_len)
    : _name(message, question_ptr, message_len)
    , _name_endp(_name.end())
{
    auto _type_val  = *reinterpret_cast<const uint16_t*>(_name_endp);
    auto _class_val = *reinterpret_cast<const uint16_t*>(_name_endp + 2);

    if constexpr (std::endian::native == std::endian::little)
    {
        _type  = { std::byteswap(_type_val) };
        _class = { std::byteswap(_class_val) };
    }
    else
    {
        _type  = { _type_val };
        _class = { _class_val };
    }
}

const uint8_t* question::end() const
{
    return _name_endp + 4;
}

const fqdn& question::name() const
{
    return _name;
}

const dns_type& question::type() const
{
    return _type;
}

const dns_class& question::class_() const
{
    return _class;
}
