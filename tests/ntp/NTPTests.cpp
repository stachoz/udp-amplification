//
// Created by stachoz on 12/2/25.
//

#include <gtest/gtest.h>
#include "ntp/NTPDecoder.h"
#include "ntp/NTPEncoder.h"


TEST(NTPEncoderTest, OutputSizeIsCorrect) {
    auto packet = NTPEncoder::encode(1);
    EXPECT_EQ(packet.size(), 12);
}
TEST(NTPEncoderTest, HeaderFlagsAreCorrect) {
    auto packet = NTPEncoder::encode(1);

    EXPECT_EQ(packet[0], 0x16);
    EXPECT_EQ(packet[1], 0x02);
}

TEST(NTPEncoderTest, SequenceNumberIsBigEndian) {
    uint16_t seq_num = 0x0102;
    auto packet = NTPEncoder::encode(seq_num);

    EXPECT_EQ(packet[2], 0x01);
    EXPECT_EQ(packet[3], 0x02);
}

TEST(NTPEncoderTest, PayloadFieldsAreZero) {
    auto packet = NTPEncoder::encode(123);

    EXPECT_EQ(packet[4], 0);
    EXPECT_EQ(packet[5], 0);

    EXPECT_EQ(packet[10], 0);
    EXPECT_EQ(packet[11], 0);
}

TEST(NTPDecoderTest, ThrowsOnEmptyBuffer) {
    std::vector<uint8_t> empty_buffer;
    EXPECT_THROW(NTPDecoder::decode(empty_buffer), std::runtime_error);

    std::vector<uint8_t> short_buffer(11, 0); // 11 bytes (too short)
    EXPECT_THROW(NTPDecoder::decode(short_buffer), std::runtime_error);
}

TEST(NTPDecoderTest, ParsesValidResponseHeaders) {
    std::vector<uint8_t> buffer = {
        0x16, 0x82,
        0x00, 0x05, // Sequence = 5
        0x00, 0x00, // Status
        0x00, 0x00, // AssocID
        0x00, 0x00, // Offset
        0x00, 0x00  // Count = 0
    };

    auto res = NTPDecoder::decode(buffer);

    EXPECT_EQ(res.version, 2);
    EXPECT_EQ(res.mode, 6);
    EXPECT_EQ(res.opcode, 2);
    EXPECT_TRUE(res.is_response);
    EXPECT_FALSE(res.has_error);
    EXPECT_EQ(res.sequence, 5);
}

TEST(NTPDecoderTest, ExtractsPayloadString) {
    std::string expected_payload = "version=test";
    uint16_t count = expected_payload.length(); // 12 or 0x000C

    std::vector<uint8_t> buffer = {
        0x16, 0x82,
        0x00, 0x01,
        0x00, 0x00,
        0x00, 0x00,
        0x00, 0x00,
        0x00, static_cast<uint8_t>(count)
    };

    buffer.insert(buffer.end(), expected_payload.begin(), expected_payload.end());

    auto res = NTPDecoder::decode(buffer);

    EXPECT_EQ(res.count, 12);
    EXPECT_EQ(res.data_string, expected_payload);
}

TEST(NTPDecoderTest, HandlesTruncatedPayloadSafe) {
    std::vector<uint8_t> buffer = {
        0x16, 0x82, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x50
    };

    // But we only push 5 bytes
    buffer.push_back('H'); buffer.push_back('e'); buffer.push_back('l');
    buffer.push_back('l'); buffer.push_back('o');

    auto res = NTPDecoder::decode(buffer);

    EXPECT_EQ(res.data_string, "Hello");
}