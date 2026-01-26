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
    static ScanResult probeRange(uint32_t start_ip, uint32_t end_ip, int port, const std::vector<uint8_t>& payload) {

        ScanResult res;
        int sock = socket(AF_INET, SOCK_DGRAM, 0);

        fcntl(sock, F_SETFL, fcntl(sock, F_GETFL, 0) | O_NONBLOCK);

        for (uint32_t ip = start_ip; ip <= end_ip; ++ip) {
            sockaddr_in target{};
            target.sin_family = AF_INET;
            target.sin_port = htons(port);
            target.sin_addr.s_addr = htonl(ip);

            const int s = sendto(sock, payload.data(), payload.size(), 0, reinterpret_cast<struct sockaddr *>(&target), sizeof(target));
            if (s > 0) {
                res.sent += s;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        char buf[65535];
        sockaddr_in sender{};
        socklen_t slen = sizeof(sender);

        const auto start_time = std::chrono::steady_clock::now();
        while (std::chrono::steady_clock::now() - start_time < std::chrono::seconds(3)) {
            int r = recvfrom(sock, buf, sizeof(buf), 0, reinterpret_cast<struct sockaddr *>(&sender), &slen);
            if (r > 0) {
                res.received += r;
                char ip_str[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &sender.sin_addr, ip_str, INET_ADDRSTRLEN);
                res.vulnerable_ips.push_back(ip_str);
            }
        }

        close(sock);
        return res;
    }
};