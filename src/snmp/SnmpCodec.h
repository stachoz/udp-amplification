#pragma once
#include <vector>
#include <cstdint>

class SnmpCodec {
public:
    static std::vector<uint8_t> encodeSnmpRequest();
};