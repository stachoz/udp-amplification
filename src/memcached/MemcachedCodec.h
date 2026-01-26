#pragma once
#include <cstdint>
#include <vector>

#include "MemcachedStructures.h"

class MemcachedCodec {
public:
    static std::vector<uint8_t> encodeMemcachedStats() {
        std::vector<uint8_t> packet(sizeof(MemcachedUdpHeader));
        auto* h = reinterpret_cast<MemcachedUdpHeader*>(packet.data());
        h->request_id = htons(1);
        h->sequence_num = htons(0);
        h->num_datagrams = htons(1);
        h->reserved = 0;

        std::string cmd = "stats\r\n";
        packet.insert(packet.end(), cmd.begin(), cmd.end());
        return packet;
    }
};
