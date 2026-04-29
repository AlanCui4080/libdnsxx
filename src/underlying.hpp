#pragma once

#include <cstdint>

namespace libdnsxx
{
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define _LIBDNSXX_IS_LITTLE_ENDIAN (1)
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define _LIBDNSXX_IS_BIG_ENDIAN (1)
#else
#error "unsupported platform, the endian is neither BIG BYTE nor LITTLE BYTE"
#endif

    enum dns_rcode
    {
        // REC 1035 p.26
        NOERROR  = 0,
        FORMERR  = 1,
        SERVFAIL = 2,
        NXDOMAIN = 3,
        NOTIMP   = 4,
        REFUSED  = 5,

        // YXDOMAIN = 6,
        // XRRSET   = 7,
        // NOTAUTH  = 8,
        // NOTZONE  = 9,
    };

    struct dns_header
    {
        uint16_t id; // query unique id
#if _LIBDNSXX_IS_LITTLE_ENDIAN
        uint16_t rcode : 4;    //
        uint16_t reserved : 3; //
        uint16_t ra : 1;       // Recursion Available
        uint16_t rd : 1;       // Recursion Desired
        uint16_t tc : 1;       // TrunCation
        uint16_t aa : 1;       // Authoritative Answer
        uint16_t opcode : 4;   //
        uint16_t qr : 1;       // Query = 0, Response = 1
#elif _LIBDNSXX_IS_BIG_ENDIAN
        uint16_t reserved : 3;
        uint16_t ra : 1;
        uint16_t rd : 1;
        uint16_t tc : 1;
        uint16_t aa : 1;
        uint16_t opcode : 4;
        uint16_t qr : 1;
        uint16_t rcode : 4;
#endif
        uint16_t qdcount;
        uint16_t ancount;
        uint16_t nscount;
        uint16_t arcount;
    };

    static_assert(
        sizeof(dns_header) == 12,
        "sizeof struct dns_header is not equal to 12 bytes, is that packed?"
    );

    enum dns_type : uint16_t
    {
        TYPE_A  = 1,
        TYPE_NS = 2,
        // MD    = 3, obsoleted by RFC 973
        // MF    = 4, obsoleted by RFC 973
        TYPE_CNAME = 5,
        TYPE_SOA   = 6,
        // MB    = 7, unlikely to be ever adopted, RFC2505
        // MG    = 8, unlikely to be ever adopted, RFC2505
        // MR    = 9, unlikely to be ever adopted, RFC2505
        // _NULL = 10, obsoleted by RFC 1035
        // WKS   = 11, obsoleted by RFC 1123
        TYPE_PTR = 12,
        // HINFO = 13, few used, RFC 8482
        // MINFO = 14, unlikely to be ever adopted, RFC2505
        TYPE_MX  = 15,
        TYPE_TXT = 16,

        TYPE_AAAA = 28,

        // AXFR  = 252, we will not implement it yet
        // MAILB = 253, unlikely to be ever adopted, RFC2505
        // MAILA = 254, obsoleted by RFC 973
        TYPE_ALL = 255, // RFC 8482, let's just consider is as IN, // TODO

    };

    enum dns_class : uint16_t
    {
        CLASS_IN = 1,
        CLASS_CS = 2,
        CLASS_CH = 3,
        CLASS_HS = 4,

        CLASS_ALL = 255, // let's just consider is as IN, // TODO
    };

} // namespace libdnsxx
