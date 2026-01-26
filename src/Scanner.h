#pragma once

#include <fcntl.h>
#include <string>
#include <thread>
#include <vector>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

struct ScanResult {
    long long sent = 0;
    long long received = 0;
    std::vector<std::string> vulnerable_ips;
};

class Scanner {
public:
    static ScanResult probeRange(uint32_t start_ip, uint32_t end_ip, int port, const std::vector<uint8_t>& payload);
};