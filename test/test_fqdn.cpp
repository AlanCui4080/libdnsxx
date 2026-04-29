#include "../src/fqdn.hpp"

#include <cstdint>
#include <gtest/gtest.h>

TEST(test_fqdn_constructor, regular_short)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
    );

    libdnsxx::fqdn fqdn{ qname, qname, 12 };

    EXPECT_STREQ(fqdn.c_str(), "F.ISI.ARPA.");
}

TEST(test_fqdn_constructor, compressed)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
        "\x03"
        "FOO"
        "\xC0\x00"
        "\xC0\x06"
    );

    libdnsxx::fqdn fqdn{ qname, qname, 21 };
    libdnsxx::fqdn fqdn2{ qname, qname + 12, 21 };
    libdnsxx::fqdn fqdn3{ qname, qname + 18, 21 };

    EXPECT_STREQ(fqdn.c_str(), "F.ISI.ARPA.");
    EXPECT_STREQ(fqdn2.c_str(), "FOO.F.ISI.ARPA.");
    EXPECT_STREQ(fqdn3.c_str(), "ARPA.");
}

TEST(test_fqdn_constructor, regular_long)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x08"
        "ABCDEFGH"
        "\x08"
        "FAFAFAFA"
        "\x08"
        "A5A5A5A5"
        "\x08"
        "ABCDEFGH"
        "\x08"
        "FAFAFAFA"
        "\x08"
        "A5A5A5A5"
        "\x08"
        "ABCDEFGH"
        "\x08"
        "FAFAFAFA"
        "\x08"
        "A5A5A5A5"
        "\x08"
        "ABCDEFGH"
        "\x08"
        "FAFAFAFA"
        "\x08"
        "A5A5A5A5"
        "\x00"
    );

    libdnsxx::fqdn fqdn{ qname, qname, 109 };

    EXPECT_STREQ(
        fqdn.c_str(),
        "ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5."
    );
}

TEST(test_fqdn_constructor, root_only)
{
    auto qname = reinterpret_cast<const uint8_t*>("\x00");

    libdnsxx::fqdn fqdn{ qname, qname, 1 };

    EXPECT_STREQ(fqdn.c_str(), ".");
}

TEST(test_fqdn_constructor, overflow_tag)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x24"
        "ARPA"
        "\x00"
    );

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(qname, qname, 12), std::runtime_error);
}

TEST(test_fqdn_constructor, unsupported_tag)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\xAA"
    );

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(qname, qname, 12), std::logic_error);
}

TEST(test_fqdn_constructor, oversize_label)
{
    auto qname = reinterpret_cast<const uint8_t*>(
        "\x3F"
        "ABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFG"
        "\x3F"
        "ABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFG"
        "\x3F"
        "ABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFG"
        "\x3F"
        "ABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFG"
        "\x3F"
        "ABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFGHABCDEFG"
        "\x00"
    );

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(qname, qname, 321), std::runtime_error);
}
