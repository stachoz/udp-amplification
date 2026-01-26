#pragma once 

#include <string>
#include <set>
#include <cstdint> 

class MemcachedScanner {
private:
    // Statystyki
    long long udp_sent_bytes;
    long long udp_recv_bytes;
    long long tcp_sent_bytes;
    long long tcp_recv_bytes;
    
    std::set<std::string> udp_vulnerable_ips; 
    std::set<std::string> tcp_open_ips;

    // Funkcje pomocnicze
    long long check_tcp_port_and_measure(uint32_t ip, int port);
    void generate_report(const std::string& start_ip, const std::string& end_ip);

public:
    MemcachedScanner(); // Konstruktor
    void run_scan(const char* start_ip_str, const char* end_ip_str);
};