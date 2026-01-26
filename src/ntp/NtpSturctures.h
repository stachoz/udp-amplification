#include <vector>
#include <cstdint>
#include <cstring>
#include <arpa/inet.h>
#include <span>

// Mode 6 Header (ntpq) - 12 bytes
struct NtpMode6Packet {
    uint8_t  li_vn_mode; // LI(0), VN(4), Mode(6) = 0x26
    uint8_t  rem_op;     // Response(0), Error(0), More(0), OpCode(2=READVAR)
    uint16_t sequence;   // Transaction ID
    uint16_t status;
    uint16_t assoc_id;   // 0 for system variables
    uint16_t offset;
    uint16_t count;      // Length of data following header
};

// Mode 7 Header (ntpdc) - 8 bytes + optional data
struct NtpMode7Packet {
    uint8_t  rm_vn_mode; // Response(0), More(0), VN(2), Mode(7) = 0x17
    uint8_t  auth_seq;   // Auth(0), Sequence(0)
    uint8_t  implementation; // 3 = XNTPD
    uint8_t  request_code;   // 42 = MON_GETLIST
    uint16_t err_nitems;     // Error(0), Count(0)
    uint16_t mbz_itemsize;   // Must be Zero(0), Size(0)
};