#include "MemcachedScanner.hpp"

#include <iostream>
#include <fstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <cstring>
#include <vector>
#include <thread> 
#include <chrono> 

// Konstruktor - inicjalizacja zmiennych
MemcachedScanner::MemcachedScanner() 
    : udp_sent_bytes(0), udp_recv_bytes(0), tcp_sent_bytes(0), tcp_recv_bytes(0) {}

// Prywatna funkcja do sprawdzania TCP
long long MemcachedScanner::check_tcp_port_and_measure(uint32_t ip, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;

    struct timeval timeout;
    timeout.tv_sec = 1; 
    timeout.tv_usec = 0; 

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    struct sockaddr_in target;
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = htonl(ip);

    if (connect(sock, (struct sockaddr*)&target, sizeof(target)) < 0) {
        close(sock);
        return -1;
    }

    const char* cmd = "stats\r\n";
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        close(sock);
        return -1;
    }

    long long total_received = 0;
    char buffer[4096];
    
    while (true) {
        int len = recv(sock, buffer, sizeof(buffer), 0);
        if (len <= 0) break; 
        total_received += len;
    }
    
    close(sock);
    return total_received;
}

// Główna funkcja skanująca
void MemcachedScanner::run_scan(const char* start_ip_str, const char* end_ip_str) {
    // Reset statystyk przed każdym nowym uruchomieniem
    udp_sent_bytes = 0; udp_recv_bytes = 0;
    tcp_sent_bytes = 0; tcp_recv_bytes = 0;
    udp_vulnerable_ips.clear(); tcp_open_ips.clear();

    struct in_addr start_addr, end_addr;
    if (inet_pton(AF_INET, start_ip_str, &start_addr) <= 0 || 
        inet_pton(AF_INET, end_ip_str, &end_addr) <= 0) {
        std::cerr << "[MEMCACHED] Blad parsowania IP!" << std::endl;
        return;
    }

    uint32_t start_ip = ntohl(start_addr.s_addr);
    uint32_t end_ip   = ntohl(end_addr.s_addr);

    if (start_ip > end_ip) {
        std::cerr << "[MEMCACHED] BLAD: IP startowe wieksze niz koncowe!" << std::endl;
        return;
    }

    std::cout << "\n[START] Skaner Memcached: " << start_ip_str << " - " << end_ip_str << "\n";

    // UDP 
    std::cout << "[Memcached] Skanowanie UDP..." << std::endl;
    int udp_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (udp_sock >= 0) {
        int flags = fcntl(udp_sock, F_GETFL, 0); 
        fcntl(udp_sock, F_SETFL, flags | O_NONBLOCK);

        char message[15]; 
        memset(message, 0, sizeof(message)); 
        message[0] = 0; message[1] = 1; 
        message[4] = 0; message[5] = 1; 
        memcpy(message + 8, "stats\r\n", 7); 

        for (uint32_t current_ip = start_ip; current_ip <= end_ip; ++current_ip) {
            struct sockaddr_in target;
            memset(&target, 0, sizeof(target));
            target.sin_family = AF_INET;
            target.sin_port = htons(11211);
            target.sin_addr.s_addr = htonl(current_ip);

            int sent = sendto(udp_sock, message, 15, 0, (struct sockaddr*)&target, sizeof(target));
            if (sent > 0) udp_sent_bytes += sent;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        char buffer[65535];
        struct sockaddr_in sender;
        socklen_t sender_len = sizeof(sender);
        int max_loops = 30; 

        for (int i = 0; i < max_loops; i++) {
            while (true) {
                int received = recvfrom(udp_sock, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&sender, &sender_len);
                if (received < 0) break;

                udp_recv_bytes += received;
                char sender_ip_str[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &(sender.sin_addr), sender_ip_str, INET_ADDRSTRLEN);
                udp_vulnerable_ips.insert(std::string(sender_ip_str));
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        close(udp_sock);
    }

    // TCP
    std::cout << "[Memcached] Skanowanie TCP..." << std::endl;
    for (uint32_t current_ip = start_ip; current_ip <= end_ip; ++current_ip) {
        struct in_addr ip_addr;
        ip_addr.s_addr = htonl(current_ip);
        
        char ip_str_buf[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &ip_addr, ip_str_buf, INET_ADDRSTRLEN);

        long long received_bytes = check_tcp_port_and_measure(current_ip, 11211);

        if (received_bytes >= 0) {
            tcp_open_ips.insert(std::string(ip_str_buf));
            tcp_recv_bytes += received_bytes;
            tcp_sent_bytes += 7; 
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    generate_report(start_ip_str, end_ip_str);
}

// Funkcja generowania raportu
void MemcachedScanner::generate_report(const std::string& start_ip, const std::string& end_ip) {
    std::ofstream reportFile("scan_results_memcached.txt");
    if (reportFile.is_open()) {
        
        // 1. NAGŁÓWEK GŁÓWNY
        reportFile << "===========================================\n";
        reportFile << "RAPORT SKANOWANIA MEMCACHED\n";
        reportFile << "===========================================\n\n";
        reportFile << "Zakres: " << start_ip << " - " << end_ip << "\n\n";

        // 2. SEKCJA UDP
        reportFile << "===========================================\n";
        reportFile << "UDP\n";
        reportFile << "===========================================\n\n";

        if (udp_vulnerable_ips.empty()) {
            reportFile << "Brak odpowiedzi (Serwery bezpieczne/zablokowane)\n";
        } else {
            reportFile << "[PODATNY]:\n";
            for (const auto& ip : udp_vulnerable_ips) {
                reportFile << ip << "\n";
            }
        }
        
        // Statystyki UDP
        reportFile << "Wyslano (UDP): " << udp_sent_bytes << " B\n";
        reportFile << "Odebrano (UDP): " << udp_recv_bytes << " B\n";

        double real_amp = 0.0;
        if (udp_sent_bytes > 0) real_amp = (double)udp_recv_bytes / udp_sent_bytes;
        reportFile << "Realne Wzmocnienie (UDP): " << (long long)real_amp << "x\n\n";

        // 3. SEKCJA TCP
        reportFile << "===========================================\n";
        reportFile << "TCP\n";
        reportFile << "===========================================\n\n";

        if (!tcp_open_ips.empty()) {
            reportFile << "[OTWARTY TCP]:\n";
            for (const auto& ip : tcp_open_ips) {
                reportFile << ip << "\n";
            }
            reportFile << "\n";
        } else {
            reportFile << "Brak otwartych portow TCP.\n\n";
        }

        // Statystyki TCP
        reportFile << "Wyslano (TCP): " << tcp_sent_bytes << " B\n";
        reportFile << "Odebrano (TCP): " << tcp_recv_bytes << " B\n";

        double theo_amp = 0.0;
        if (tcp_sent_bytes > 0) theo_amp = (double)tcp_recv_bytes / tcp_sent_bytes;
        
        reportFile << "Teoretyczne Wzmocnienie: " << (long long)theo_amp << "x\n";

        reportFile.close();
        std::cout << "[Memcached] Raport zapisany w scan_results_memcached.txt\n";
    }
}