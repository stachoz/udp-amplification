//
// Created by stachoz on 12/2/25.
//

#pragma once
#include <cstdint>
#include <string>
#include <vector>

constexpr uint8_t  NTP_VERSION_2 = 2;
constexpr uint8_t  MODE_CONTROL = 6;
constexpr uint8_t  OP_READ_VAR = 2;

struct NtpRequest {
    uint8_t li_vn_mode {2}; /// Byte 0: LI (2), VN (3), Mode (3)
    uint8_t rem_op {0};     /// Byte 1: R(1), E(1), M(1), Opcode(5)
    uint16_t sequence {0};  /// Sequence Number
    uint16_t status {0};    /// Status
    uint16_t assoc_id {0};  /// Association ID (0 for system variables)
    uint16_t offset {0};    /// offset
    uint16_t count {};      /// length of data in payload
    std::vector<uint8_t> data {};

    NtpRequest() {
        li_vn_mode = (0 << 6) | (NTP_VERSION_2 << 3) | MODE_CONTROL;

        rem_op = (0 << 7) | (0 << 6) | (0 << 5) | OP_READ_VAR;
        sequence = 0;
        status = 0;
        assoc_id = 0;
        offset = 0;
        count = 0;
    }
};


struct NtpResponse {
    uint8_t version {};
    uint8_t mode {};
    uint8_t opcode {};
    bool is_response {};
    bool has_error {};
    bool more_fragments {};
    uint16_t sequence {};
    uint16_t count {};
    std::string data_string {};
};

