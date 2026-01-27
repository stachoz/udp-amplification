#pragma once
#include <cstdint>
#include <vector>

class DnsCodec {
public:
    static std::vector<uint8_t> encodeDnsRequest();
};
