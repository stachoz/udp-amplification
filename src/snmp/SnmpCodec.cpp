#include "SnmpCodec.h"

std::vector<uint8_t> SnmpCodec::encodeSnmpRequest() {
    const unsigned char snmp_raw[] = {
        0x30, 0x29,             // Sequence
        0x02, 0x01, 0x01,       // Version: v2c
        0x04, 0x06,             // Community String Length
        0x70, 0x75, 0x62, 0x6c, 0x69, 0x63, // "public"
        0xa0, 0x1c,             // GetRequest PDU
        0x02, 0x04, 0x11, 0x22, 0x33, 0x44, // Request ID
        0x02, 0x01, 0x00,       // Error: 0
        0x02, 0x01, 0x00,       // Error Index: 0
        0x30, 0x0e,             // VarBindList Length
        0x30, 0x0c,             // VarBind Length
        0x06, 0x08,             // OID Length
        0x2b, 0x06, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, // OID: 1.3.6.1.2.1.1.1.0
        0x05, 0x00              // Value: Null
    };

    return std::vector<uint8_t>(std::begin(snmp_raw), std::end(snmp_raw));
}