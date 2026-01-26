#pragma once

#include <iostream>
#include <span>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>

#include "ntp/NtpCodec.cpp"

class NetworkDriver {
public:
    static void send_and_receive(const std::string& ip, const std::vector<uint8_t>& request, bool is_mode6) {
        const int sock = socket(AF_INET, SOCK_DGRAM, 0);

        timeval tv {};
        tv.tv_sec = 2;
        tv.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(123);
        server_addr.sin_addr.s_addr = inet_addr(ip.c_str());

        sendto(sock, request.data(), request.size(), 0, reinterpret_cast<sockaddr *>(&server_addr), sizeof(server_addr));

        uint8_t recv_buf[4096];
        ssize_t received = recv(sock, recv_buf, sizeof(recv_buf), 0);

        if (received < 0) {
            std::cerr << "Timeout or Error: No response from " << ip << std::endl;
        }
        else {
            const std::span<const uint8_t> resp{recv_buf, static_cast<size_t>(received)};
            if (is_mode6) {
                NtpCodec::decode_readvar_response(resp);
            }
            else {
                NtpCodec::decode_monlist_response(resp);
            }
        }
        close(sock);
    }
};
