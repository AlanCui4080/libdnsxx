#include "../src/name.hpp"

#include <cstdint>
#include <gtest/gtest.h>

TEST(test_name_constructor, regular_short)
{
    auto data = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
    );

    libdnsxx::name name{ data, data, 12 };

    EXPECT_STREQ(name.c_str(), "F.ISI.ARPA.");
}

TEST(test_name_constructor, compressed)
{
    auto data = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::name name{ data, data, 20 };
    libdnsxx::name name2{ data, data + 12, 20 };
    libdnsxx::name name3{ data, data + 18, 20 };

    EXPECT_STREQ(name.c_str(), "F.ISI.ARPA.");
    EXPECT_STREQ(name2.c_str(), "FOO.F.ISI.ARPA.");
    EXPECT_STREQ(name3.c_str(), "ARPA.");
}

TEST(test_name_constructor, regular_long)
{
    auto data = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::name name{ data, data, 109 };

    EXPECT_STREQ(
        name.c_str(),
        "ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5.ABCDEFGH.FAFAFAFA.A5A5A5A5."
    );
}

TEST(test_name_constructor, root_only)
{
    auto data = reinterpret_cast<const uint8_t*>("\x00");

    libdnsxx::name name{ data, data, 1 };

    EXPECT_STREQ(name.c_str(), ".");
}

TEST(test_name_constructor, overflow_tag)
{
    auto data = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x24"
        "ARPA"
        "\x00"
    );

    EXPECT_THROW(auto name = libdnsxx::name(data, data, 12), std::runtime_error);
}

TEST(test_name_constructor, unsupported_tag)
{
    auto data = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\xAA"
    );

    EXPECT_THROW(auto name = libdnsxx::name(data, data, 12), std::logic_error);
}

TEST(test_name_constructor, oversize_label)
{
    auto data = reinterpret_cast<const uint8_t*>(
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

    EXPECT_THROW(auto name = libdnsxx::name(data, data, 321), std::runtime_error);
}

TEST(test_name_end, regular_short)
{
    auto data = reinterpret_cast<const uint8_t*>(
        "\x01"
        "F"
        "\x03"
        "ISI"
        "\x04"
        "ARPA"
        "\x00"
    );

    libdnsxx::name name{ data, data, 12 };

    EXPECT_EQ(name.end(), data + 12);
}

TEST(test_name_end, regular_long)
{
    auto data = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::name name{ data, data, 109 };

    EXPECT_EQ(name.end(), data + 109);
}

TEST(test_name_end, compressed)
{
    auto data = reinterpret_cast<const uint8_t*>(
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

    libdnsxx::name name{ data, data, 20 };
    libdnsxx::name name2{ data, data + 12, 20 };
    libdnsxx::name name3{ data, data + 18, 20 };

    EXPECT_STREQ(name.c_str(), "F.ISI.ARPA.");
    EXPECT_STREQ(name2.c_str(), "FOO.F.ISI.ARPA.");
    EXPECT_STREQ(name3.c_str(), "ARPA.");

    EXPECT_EQ(name.end(), data + 12);
    EXPECT_EQ(name2.end(), data + 18);
    EXPECT_EQ(name3.end(), data + 20);
}
