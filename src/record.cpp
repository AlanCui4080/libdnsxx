#include "record.hpp"
#include "fqdn.hpp"

using namespace libdnsxx;

record::record(const uint8_t* message, const uint8_t* record_ptr, size_t message_len)
    : _name(message, record_ptr, message_len)
    , _name_endp(_name.end())
{
    auto _type_val  = *reinterpret_cast<const uint16_t*>(_name_endp);
    auto _class_val = *reinterpret_cast<const uint16_t*>(_name_endp + 2);
    auto _ttl_val   = *reinterpret_cast<const uint32_t*>(_name_endp + 4);

    if (std::endian::native == std::endian::little)
    {
        _type  = { std::byteswap(_type_val) };
        _class = { std::byteswap(_class_val) };
        _ttl   = { std::byteswap(_ttl_val) };
    }
    else
    {
        _type  = { _type_val };
        _class = { _class_val };
        _ttl   = { _ttl_val };
    }
}

const uint8_t* record::end() const
{
    return _name_endp + 4;
}

const fqdn& record::name() const
{
    return _name;
}

const dns_type& record::type() const
{
    return _type;
}

const dns_class& record::class_() const
{
    return _class;
}
