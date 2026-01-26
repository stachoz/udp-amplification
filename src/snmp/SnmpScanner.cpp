#include "SnmpScanner.hpp"
#include "snmp/snmp.h" //C function run_snmp_attack

#include <iostream>
#include <stdexcept>   
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#endif


SnmpScanner::SnmpScanner(int port) : target_port(port) {
}

void SnmpScanner::run_scan(const char* start_ip_str, const char* end_ip_str) {
    std::cout << "[SNMP] Starting scan for range: " << start_ip_str << " - " << end_ip_str
        << " on port: " << this->target_port << std::endl;
    try {
        uint32_t start_val = convert_ip_to_int(start_ip_str);
        uint32_t end_val = convert_ip_to_int(end_ip_str);

        validate_range(start_val, end_val);
        for (uint32_t current_val = start_val; current_val <= end_val; current_val++) {
            std::string current_ip = convert_int_to_ip(current_val);

            run_snmp_attack(current_ip.c_str(), this->target_port);
        }
        std::cout << "[SNMP] Scan completed successfully." << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "[SNMP] CRITICAL ERROR: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "[SNMP] Unknown error." << std::endl;
    }
}

uint32_t SnmpScanner::convert_ip_to_int(const std::string& ip_str) {
    struct in_addr addr;
    if (inet_pton(AF_INET, ip_str.c_str(), &addr) != 1) {
        throw std::invalid_argument("Invalid IP address format: " + ip_str);
    }
    return ntohl(addr.s_addr);
}

std::string SnmpScanner::convert_int_to_ip(uint32_t ip_val) {
    char ip_buffer[INET_ADDRSTRLEN];
    struct in_addr addr;
    addr.s_addr = htonl(ip_val);
    if (!inet_ntop(AF_INET, &addr, ip_buffer, INET_ADDRSTRLEN)) {
        throw std::runtime_error("Internal error: Failed to convert IP to string.");
    }

    return std::string(ip_buffer);
}

void SnmpScanner::validate_range(uint32_t start, uint32_t end) {
    if (start > end) {
        throw std::logic_error("Start IP is greater than end IP.");
    }
}