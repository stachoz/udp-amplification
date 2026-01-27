#pragma once
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <arpa/inet.h>
#include <netinet/in.h>

#include "Scanner.h"
#include "memcached/MemcachedCodec.h"
#include "ntp/NtpCodec.h"
#include "snmp/SnmpCodec.h"
#include "dns/DnsCodec.h"

class DDOSScannerLogic {
public:
    DDOSScannerLogic(const std::string &start_ip, const std::string &end_ip);

    void scan() const;

private:
    void process_memcached_requests(uint32_t s_ip, uint32_t e_ip) const;

    void process_ntp_requests(uint32_t s_ip, uint32_t e_ip) const;

    void process_snmp_requests(uint32_t s_ip, uint32_t e_ip) const;

    void process_dns_requests(uint32_t s_ip, uint32_t e_ip) const;

    static uint32_t ipToLong(const std::string& ip);

    static void calculate_amplification(const ScanResult& mem_res);

    std::string start_ip;
    std::string end_ip;
    std::unique_ptr<Scanner> network_scanner = std::make_unique<Scanner>();
};
