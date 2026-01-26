#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <netinet/in.h>

struct MemcachedUdpHeader {
    uint16_t request_id;   // ID żądania
    uint16_t sequence_num; // Numer sekwencyjny
    uint16_t num_datagrams;// Liczba datagramów (zwykle 1)
    uint16_t reserved;     // Zarezerwowane
};
