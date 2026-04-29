#include "../src/question.hpp"

#include <gtest/gtest.h>

TEST(test_question_constructor, regular_short)
{
    auto question = reinterpret_cast<const uint8_t*>(
        "\x07\x65\x78\x61\x6d\x70\x6c\x65\x03\x63\x6f\x6d\x00\x00\x01\x00\x01"
    );

    libdnsxx::question q{ question, question, 17 };

    EXPECT_STREQ(q.name().c_str(), "example.com.");
    EXPECT_EQ(q.class_(), libdnsxx::dns_class::CLASS_IN);
    EXPECT_EQ(q.type(), libdnsxx::dns_type::TYPE_A);
}

TEST(test_question_constructor, regular_long)
{
    auto question = reinterpret_cast<const uint8_t*>(
        "\x04"
        "this"
        "\x02"
        "is"
        "\x01"
        "a"
        "\x06"
        "really"
        "\x04"
        "long"
        "\x05"
        "query"
        "\x03"
        "but"
        "\x06"
        "dosent"
        "\x05"
        "break"
        "\x04"
        "rule"
        "\x02"
        "or"
        "\x03"
        "dns"
        "\x04"
        "arpa"
        "\x00\x00\x01\x00\x01"
    );

    libdnsxx::question q{ question, question, 67 };

    EXPECT_STREQ(q.name().c_str(), "this.is.a.really.long.query.but.dosent.break.rule.or.dns.arpa.");
    EXPECT_EQ(q.class_(), libdnsxx::dns_class::CLASS_IN);
    EXPECT_EQ(q.type(), libdnsxx::dns_type::TYPE_A);
}
