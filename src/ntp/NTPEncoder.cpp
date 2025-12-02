//
// Created by stachoz on 12/2/25.
//

#include "NTPEncoder.h"

std::vector<uint8_t> NTPEncoder::encode(uint16_t seqNum) {
    NtpRequest packet {};
    packet.sequence = htons(seqNum);
    packet.status = 0;
    packet.assoc_id = 0;
    packet.offset = 0;
    packet.count = 0;

    std::vector<uint8_t> buffer;
    buffer.reserve(12);

    buffer.push_back(packet.li_vn_mode);
    buffer.push_back(packet.rem_op);

    // 1. Sequence
    // buffer.push_back((seqNum >> 8) & 0xFF);
    // buffer.push_back(seqNum & 0xFF);

    buffer.push_back((seqNum >> 8) & 0xFF);
    buffer.push_back(seqNum & 0xFF);

    buffer.push_back(0); buffer.push_back(0);

    buffer.push_back(0); buffer.push_back(0);

    buffer.push_back(0); buffer.push_back(0);

    buffer.push_back(0); buffer.push_back(0);

    return buffer;
}
