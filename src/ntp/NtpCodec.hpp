#pragma once
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

#include "NtpSturctures.hpp"

class NtpCodec {
public:
    // --- Mode 6: READVAR (rv) ---
    static std::vector<uint8_t> encode_readvar(uint16_t seq) {
        NtpMode6Packet pkt{};
        pkt.li_vn_mode = (0 << 6) | (4 << 3) | 6; // VN 4, Mode 6
        pkt.rem_op     = 2;                      // OpCode: READVAR
        pkt.sequence   = htons(seq);

        std::vector<uint8_t> buffer(sizeof(pkt));
        std::memcpy(buffer.data(), &pkt, sizeof(pkt));
        return buffer;
    }

    static void decode_readvar_response(std::span<const uint8_t> data) {
        if (data.size() < sizeof(NtpMode6Packet)) return;

        auto* header = reinterpret_cast<const NtpMode6Packet*>(data.data());
        uint16_t payload_len = ntohs(header->count);

        std::string_view payload(
            reinterpret_cast<const char*>(data.data() + sizeof(NtpMode6Packet)),
            std::min(static_cast<size_t>(payload_len), data.size() - sizeof(NtpMode6Packet))
        );
        std::cout << "received size: " << payload.size() << " bytes." << std::endl;
        std::cout << "[Mode 6] Server Variables:" << std::endl;

        for (char c : payload) {
            if (c == '\r') {
                continue;
            }
            if (std::isprint(static_cast<unsigned char>(c)) || c == '\n' || c == '\t') {
                std::cout << c;
            }
            else if (c == '\0') {
                break;
            }
        }
        std::cout << std::endl << std::flush;
    }

    // --- Mode 7: MONLIST ---
    static std::vector<uint8_t> encode_monlist() {
        NtpMode7Packet pkt{};
        pkt.rm_vn_mode = (2 << 3) | 7; // VN 2, Mode 7
        pkt.implementation = 3;        // ntp.org implementation
        pkt.request_code = 42;         // MON_GETLIST

        std::vector<uint8_t> buffer(40, 0);
        std::memcpy(buffer.data(), &pkt, sizeof(pkt));
        return buffer;
    }

    static void decode_monlist_response(std::span<const uint8_t> data) {
        if (data.size() < sizeof(NtpMode7Packet)) return;
        auto* header = reinterpret_cast<const NtpMode7Packet*>(data.data());

        uint16_t count = ntohs(header->err_nitems) & 0x0FFF;
        uint16_t size  = ntohs(header->mbz_itemsize) & 0x0FFF;

        std::cout << "[Mode 7] Monlist received: " << count << " items.\n";
    }
};
