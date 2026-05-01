#include "record.hpp"
#include "name.hpp"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <stdexcept>

using namespace libdnsxx;

record::record(const uint8_t* message, const uint8_t* record_ptr, size_t message_len)
    : _name(message, record_ptr, message_len)
    , _name_endp(_name.end())
{
    {
        auto _type_val     = *reinterpret_cast<const uint16_t*>(_name_endp);
        auto _class_val    = *reinterpret_cast<const uint16_t*>(_name_endp + 2);
        auto _ttl_val      = *reinterpret_cast<const uint32_t*>(_name_endp + 4);
        auto _rdlength_val = *reinterpret_cast<const uint16_t*>(_name_endp + 8);

        if constexpr (std::endian::native == std::endian::little)
        {
            _type     = { std::byteswap(_type_val) };
            _class    = { std::byteswap(_class_val) };
            _ttl      = { std::byteswap(_ttl_val) };
            _rdlength = { std::byteswap(_rdlength_val) };
        }
        else
        {
            _type     = { _type_val };
            _class    = { _class_val };
            _ttl      = { _ttl_val };
            _rdlength = { _rdlength_val };
        }
    }

    auto _data_ptr = _name_endp + 10;

    if (_data_ptr + _rdlength >= message + message_len)
        throw std::runtime_error("_data_ptr + _rdlength >= message + message_len");

    switch (_type)
    {
        case dns_type::TYPE_A:
            if (_rdlength != 4)
                throw std::runtime_error("_rdlength != 4 for TYPE_A record");
            a a_rr;
            memcpy(a_rr.data(), _data_ptr, 4);
            _rdata.emplace<a>(std::move(a_rr));
            break;

        case dns_type::TYPE_AAAA:
            if (_rdlength != 16)
                throw std::runtime_error("_rdlength != 16 for TYPE_A record");
            aaaa aaaa_rr;
            memcpy(aaaa_rr.data(), _data_ptr, 16);
            _rdata.emplace<aaaa>(std::move(aaaa_rr));
            break;

        case dns_type::TYPE_SOA: {
            soa authority{ message, _data_ptr, message_len };

            auto rname_endp   = authority._rname.end();
            auto _serial_val  = *reinterpret_cast<const uint32_t*>(rname_endp);
            auto _refresh_val = *reinterpret_cast<const uint32_t*>(rname_endp + 4);
            auto _retry_val   = *reinterpret_cast<const uint32_t*>(rname_endp + 8);
            auto _expire_val  = *reinterpret_cast<const uint32_t*>(rname_endp + 12);
            auto _minimum_val = *reinterpret_cast<const uint32_t*>(rname_endp + 16);

            if constexpr (std::endian::native == std::endian::little)
            {
                authority._serial  = { std::byteswap(_serial_val) };
                authority._refresh = { std::byteswap(_refresh_val) };
                authority._retry   = { std::byteswap(_retry_val) };
                authority._expire  = { std::byteswap(_expire_val) };
                authority._minimum = { std::byteswap(_minimum_val) };
            }
            else
            {
                authority._serial  = { _serial_val };
                authority._refresh = { _refresh_val };
                authority._retry   = { _retry_val };
                authority._expire  = { _expire_val };
                authority._minimum = { _minimum_val };
            }

            _rdata.emplace<soa>(std::move(authority));
        }
        break;

        default:
            _rdata.emplace<other>(std::make_shared<uint8_t[]>(_rdlength));
            memcpy(std::get<other>(_rdata).get(), _data_ptr, _rdlength);
    }
}

const uint8_t* record::end() const
{
    return _name_endp + 4;
}

const name& record::name() const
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

uint16_t record::length() const
{
    return _rdlength;
}

const record::data_t& record::data() const
{
    return _rdata;
}
