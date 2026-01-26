#pragma once

#include <string>
#include <cstdint>

class SnmpScanner {
public:
    explicit SnmpScanner(int port = 161);

    void run_scan(const char* start_ip_str, const char* end_ip_str);

private:
    int target_port;

    uint32_t convert_ip_to_int(const std::string& ip_str);
    std::string convert_int_to_ip(uint32_t ip_val);
    void validate_range(uint32_t start, uint32_t end);
};