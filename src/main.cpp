#include <iostream>
#include <string>
#include <getopt.h>
#include <arpa/inet.h>

#include "Scanner.h"
#include "memcached/MemcachedCodec.h"
#include "ntp/NtpCodec.h"

// Helper to convert IP string to host-byte-order uint32_t
uint32_t ipToLong(const std::string& ip) {
    in_addr addr;
    if (inet_pton(AF_INET, ip.c_str(), &addr) != 1) {
        throw std::runtime_error("Invalid IP address format: " + ip);
    }
    return ntohl(addr.s_addr);
}

void print_usage(const char* prog_name) {
    std::cout << "Usage: " << prog_name << " [options]\n"
              << "Options:\n"
              << "  -s, --start <ip>    Start IP address (e.g., 172.17.0.1)\n"
              << "  -e, --end <ip>      End IP address (e.g., 172.17.0.255)\n"
              << "  -h, --help          Show this help message\n";
}

int main(int argc, char* argv[]) {
    std::string start_ip_str, end_ip_str;

    static option long_options[] = {
        {"start", required_argument, 0, 's'},
        {"end",   required_argument, 0, 'e'},
        {"help",  no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "s:e:h", long_options, &option_index)) != -1) {
        switch (opt) {
            case 's': start_ip_str = optarg; break;
            case 'e': end_ip_str = optarg;   break;
            case 'h': print_usage(argv[0]);  return 0;
            default:  print_usage(argv[0]);  return 1;
        }
    }

    if (start_ip_str.empty() || end_ip_str.empty()) {
        std::cerr << "Error: Both start and end IP addresses are required.\n";
        print_usage(argv[0]);
        return 1;
    }

    try {
        uint32_t start_ip = ipToLong(start_ip_str);
        uint32_t end_ip = ipToLong(end_ip_str);

        if (start_ip > end_ip) {
            throw std::runtime_error("Start IP cannot be greater than End IP.");
        }

        Scanner scanner;

        std::cout << "[INFO] Target Range: " << start_ip_str << " to " << end_ip_str << "\n\n";

        // --- Execute Memcached Scan ---
        std::cout << "[SCAN] Probing Memcached (Port 11211) for Stats..." << std::endl;
        const auto mem_pkt = MemcachedCodec::encodeMemcachedStats();
        auto mem_res = scanner.probeRange(start_ip, end_ip, 11211, mem_pkt);

        if (mem_res.sent > 0) {
            const double amp = static_cast<double>(mem_res.received) / mem_res.sent;
            std::cout << "  >> Sent: " << mem_res.sent << " B | Recv: " << mem_res.received << " B\n";
            std::cout << "  >> Amplification: " << amp << "x\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}