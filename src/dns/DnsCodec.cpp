#include "DnsCodec.h"

std::vector<uint8_t> DnsCodec::encodeDnsRequest() {
const unsigned char dns_raw[] = {
    0x12, 0x34,             // Transaction ID
    0x01, 0x00,             // Flags: standard query
    0x00, 0x01,             // Questions
    0x00, 0x00,             // Answer RRs
    0x00, 0x00,             // Authority RRs
    0x00, 0x00,             // Additional RRs
    0x07,                   // QNAME: example
    'e','x','a','m','p','l','e',
    0x03,                   // QNAME: com
    'c','o','m',
    0x00,                   // End of QNAME
    0x00, 0x10,             // QTYPE: TXT
    0x00, 0x01              // QCLASS: IN
};

return std::vector<uint8_t>(std::begin(dns_raw), std::end(dns_raw));
}
