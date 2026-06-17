#include "test_support.hpp"
#include "net/ndjson_decoder.hpp"
using namespace kindlelichess::net;

TEST_CASE(UT_NDJSON_CHUNKING_AND_KEEPALIVE) {
    NdjsonDecoder d;
    std::vector<std::string> lines;
    CHECK_TRUE(d.feed("{\"t\":", lines));
    CHECK_TRUE(lines.empty());
    CHECK_TRUE(d.feed("1}\n\n{\"t\":2}\n", lines));
    CHECK_EQ(lines.size(), 2u);
    CHECK_EQ(lines[0], std::string("{\"t\":1}"));
    CHECK_EQ(lines[1], std::string("{\"t\":2}"));
}

TEST_CASE(UT_NDJSON_BOUNDS_AND_UTF8) {
    NdjsonDecoder small(4, 8);
    std::vector<std::string> lines;
    CHECK_TRUE(!small.feed("12345", lines));
    CHECK_TRUE(small.error() == NdjsonDecoder::Error::LineTooLarge);
    NdjsonDecoder utf;
    std::string bad;
    bad.push_back(static_cast<char>(0xff));
    bad.push_back('\n');
    CHECK_TRUE(!utf.feed(bad, lines));
    CHECK_TRUE(utf.error() == NdjsonDecoder::Error::InvalidUtf8);
}
