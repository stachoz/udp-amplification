//
// Created by stachoz on 12/2/25.
//

#include "NTPDecoder.h"

NtpResponse NTPDecoder::decode(const std::vector<uint8_t> &buffer) {
    if (buffer.size() < 12) {
        throw std::runtime_error("Packet too small to be NTP Control Message");
    }

    NtpResponse res;

    res.version = (buffer[0] >> 3) & 0x07;
    res.mode = buffer[0] & 0x07;

    res.is_response = (buffer[1] >> 7) & 0x01;
    res.has_error   = (buffer[1] >> 6) & 0x01;
    res.more_fragments = (buffer[1] >> 5) & 0x01;
    res.opcode = buffer[1] & 0x1F;

    res.sequence = (static_cast<uint16_t>(buffer[2]) << 8) | buffer[3];

    res.count = (static_cast<uint16_t>(buffer[10]) << 8) | buffer[11];

    if (buffer.size() >= 12 + res.count) {
        res.data_string = std::string(buffer.begin() + 12, buffer.begin() + 12 + res.count);
    } else {
        res.data_string = std::string(buffer.begin() + 12, buffer.end());
    }

    return res;
}
