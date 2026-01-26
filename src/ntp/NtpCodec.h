#pragma once

#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

#include "NtpSturctures.h"

class NtpCodec {
public:
    // --- Mode 6: READVAR (rv) ---
    static std::vector<uint8_t> encode_readvar(uint16_t seq);

    static void decode_readvar_response(std::span<const uint8_t> data);

    // --- Mode 7: MONLIST ---
    static std::vector<uint8_t> encode_monlist();

    static void decode_monlist_response(std::span<const uint8_t> data);
};
