#include "../src/fqdn.hpp"

#include <cstdint>
#include <gtest/gtest.h>

TEST(test_fqdn_constructor, regular_short)
{
    auto name = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
    );

    libdnsxx::fqdn fqdn{ name, name, 12 };

    EXPECT_STREQ(fqdn.c_str(), "F.ISI.ARPA.");
}

TEST(test_fqdn_constructor, compressed)
{
    auto name = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::fqdn fqdn{ name, name, 20 };
    libdnsxx::fqdn fqdn2{ name, name + 12, 20 };
    libdnsxx::fqdn fqdn3{ name, name + 18, 20 };

    EXPECT_STREQ(fqdn.c_str(), "F.ISI.ARPA.");
    EXPECT_STREQ(fqdn2.c_str(), "FOO.F.ISI.ARPA.");
    EXPECT_STREQ(fqdn3.c_str(), "ARPA.");
}

TEST(test_fqdn_constructor, regular_long)
{
    auto name = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::fqdn fqdn{ name, name, 109 };

    EXPECT_STREQ(
        fqdn.c_str(),
        "ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5."
    );
}

TEST(test_fqdn_constructor, root_only)
{
    auto name = reinterpret_cast<const uint8_t*>("\x00");

    libdnsxx::fqdn fqdn{ name, name, 1 };

    EXPECT_STREQ(fqdn.c_str(), ".");
}

TEST(test_fqdn_constructor, overflow_tag)
{
    auto name = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x24"
        "ARPA"
        "\x00"
    );

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(name, name, 12), std::runtime_error);
}

TEST(test_fqdn_constructor, unsupported_tag)
{
    auto name = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\xAA"
    );

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(name, name, 12), std::logic_error);
}

TEST(test_fqdn_constructor, oversize_label)
{
    auto name = reinterpret_cast<const uint8_t*>(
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

    EXPECT_THROW(auto fqdn = libdnsxx::fqdn(name, name, 321), std::runtime_error);
}

TEST(test_fqdn_end, regular_short)
{
    auto name = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
    );

    libdnsxx::fqdn fqdn{ name, name, 12 };

    EXPECT_EQ(fqdn.end(), name + 12);
}

TEST(test_fqdn_end, regular_long)
{
    auto name = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::fqdn fqdn{ name, name, 109 };

    EXPECT_EQ(fqdn.end(), name + 109);
}

TEST(test_fqdn_end, compressed)
{
    auto name = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::fqdn fqdn{ name, name, 20 };
    libdnsxx::fqdn fqdn2{ name, name + 12, 20 };
    libdnsxx::fqdn fqdn3{ name, name + 18, 20 };

    EXPECT_STREQ(fqdn.c_str(), "F.ISI.ARPA.");
    EXPECT_STREQ(fqdn2.c_str(), "FOO.F.ISI.ARPA.");
    EXPECT_STREQ(fqdn3.c_str(), "ARPA.");

    EXPECT_EQ(fqdn.end(), name + 12);
    EXPECT_EQ(fqdn2.end(), name + 18);
    EXPECT_EQ(fqdn3.end(), name + 20);
}
