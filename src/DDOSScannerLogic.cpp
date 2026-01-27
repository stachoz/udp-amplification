#include "DDOSScannerLogic.h"

#include <algorithm>

DDOSScannerLogic::DDOSScannerLogic(const std::string &start_ip, const std::string &end_ip): start_ip(start_ip),
    end_ip(end_ip) {
}

void DDOSScannerLogic::scan() const {
    try {
        const uint32_t s_ip = ipToLong(start_ip);
        const uint32_t e_ip = ipToLong(end_ip);

        if (s_ip > e_ip) {
            throw std::runtime_error("Start IP cannot be greater than End IP.");
        }

        std::cout << "[INFO] Target Range: " << start_ip << " to " << end_ip << "\n\n";

        process_memcached_requests(s_ip, e_ip);
        process_ntp_requests(s_ip, e_ip);
        process_snmp_requests(s_ip, e_ip);
        process_dns_requests(s_ip, e_ip);

    } catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
    }
}

void DDOSScannerLogic::process_memcached_requests(uint32_t s_ip, uint32_t e_ip) {
    std::cout << "[SCAN] Probing Memcached (Port 11211) for Stats..." << std::endl;
    const auto mem_pkt = MemcachedCodec::encodeMemcachedStats();
    const auto mem_res = Scanner::probeRange(s_ip, e_ip, 11211, mem_pkt);

    log_ip_address(mem_res);
    calculate_amplification(mem_res);
}

void DDOSScannerLogic::process_ntp_requests(uint32_t s_ip, uint32_t e_ip) {
    std::cout << "[SCAN] Probing NTP monlist request (Port 123) for Stats..." << std::endl;
    const auto monlist_req_bytes = NtpCodec::encode_monlist();
    const auto monlist_result = Scanner::probeRange(s_ip, e_ip, 123, monlist_req_bytes);

    log_ip_address(monlist_result);
    calculate_amplification(monlist_result);

    std::cout << "[SCAN] Probing NTP readvar request (Port 123) for Stats..." << std::endl;
    const auto rv_req_bytes= NtpCodec::encode_readvar();
    const auto rv_response = Scanner::probeRange(s_ip, e_ip, 123, rv_req_bytes);

    calculate_amplification(rv_response);
}

void DDOSScannerLogic::process_snmp_requests(uint32_t s_ip, uint32_t e_ip) {
    std::cout << "[SCAN] Probing SNMP (Port 161)..." << std::endl;

    const auto snmp_payload = SnmpCodec::encodeSnmpRequest();
    const auto result = Scanner::probeRange(s_ip, e_ip, 161, snmp_payload);

    log_ip_address(result);
    calculate_amplification(result);
}

void DDOSScannerLogic::process_dns_requests(uint32_t s_ip, uint32_t e_ip) {
    std::cout << "[SCAN] Probing DNS (Port 53)..." << std::endl;

    const auto dns_payload = DnsCodec::encodeDnsRequest();
    const auto result = Scanner::probeRange(s_ip, e_ip, 53, dns_payload);

    log_ip_address(result);

    calculate_amplification(result);
}


uint32_t DDOSScannerLogic::ipToLong(const std::string &ip) {
    in_addr addr {};
    if (inet_pton(AF_INET, ip.c_str(), &addr) != 1) {
        throw std::runtime_error("Invalid IP address format: " + ip);
    }
    return ntohl(addr.s_addr);
}

void DDOSScannerLogic::calculate_amplification(const ScanResult& mem_res) {
    if (mem_res.sent > 0) {
        const double amp = static_cast<double>(mem_res.received) / mem_res.sent;
        std::cout << "  >> Sent: " << mem_res.sent << " B | Recv: " << mem_res.received << " B\n";
        std::cout << "  >> Amplification: " << amp << "x\n";
    }
}

void DDOSScannerLogic::log_ip_address(const ScanResult& result) {
    if (!result.vulnerable_ips.empty()) {
        std::cout << "[IP]: " << result.vulnerable_ips[0] << std::endl;
    }
}
