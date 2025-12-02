#include <string.h>
#include <stdio.h>
#include <stdlib.h>

//Windows headers
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib") // Link library for Visual Studio
#else
// Linux/Unix headers
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#endif

int setup_snmp_payload(char* buffer, int max_len) {
    unsigned char snmp_raw[] = {
        0x30, 0x29,             // Sequence (41 bajtów)
        0x02, 0x01, 0x01,       // Version: v2c (1)
        0x04, 0x06,             // Community String Length
        0x70, 0x75, 0x62, 0x6c, 0x69, 0x63, // "public"
        0xa0, 0x1c,             // GetRequest PDU
        0x02, 0x04, 0x11, 0x22, 0x33, 0x44, // Request ID (losowe)
        0x02, 0x01, 0x00,       // Error: 0
        0x02, 0x01, 0x00,       // Error Index: 0
        0x30, 0x0e,             // VarBindList Length
        0x30, 0x0c,             // VarBind Length
        0x06, 0x08,             // OID Length (8 bajtów)
        0x2b, 0x06, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, // OID: 1.3.6.1.2.1.1.1.0
        0x05, 0x00              // Value: Null
    };

    if (max_len < sizeof(snmp_raw)) return -1;
    memcpy(buffer, snmp_raw, sizeof(snmp_raw));
    return sizeof(snmp_raw);
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("Winsock initialization failed.\n");
        return 1;
    }
#endif

    if (argc != 3) {
        printf("Usage: %s <TARGET_IP> <PORT>\n", argv[0]);
        return 1;
    }

    char* target_ip = argv[1];
    int port = atoi(argv[2]);

    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char recv_buffer[4096];

    // Create UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(target_ip);

    int payload_len = setup_snmp_payload(buffer, sizeof(buffer));
    printf("[*] Prepared SNMP packet with length: %d bytes\n", payload_len);

    printf("[*] Sending to %s:%d...\n", target_ip, port);
    sendto(sock, buffer, payload_len, 0, (const struct sockaddr*)&server_addr, sizeof(server_addr));

    // Set Timeout
#ifdef _WIN32
    DWORD timeout = 2000; // Windows (milliseconds)
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
#else
    struct timeval tv;
    tv.tv_sec = 2; // Linux (seconds)
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);
#endif

    socklen_t addr_len = sizeof(server_addr);
    int n = recvfrom(sock, recv_buffer, sizeof(recv_buffer), 0, (struct sockaddr*)&server_addr, &addr_len);

    if (n < 0) {
        printf("[-] No response (Timeout) or error.\n");
    }
    else {
        printf("[+] SUCCESS! Received response: %d bytes.\n", n);
        printf("[+] Amplification Factor: %.2fx\n", (float)n / payload_len);
    }

    // Cleanup
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif

    return 0;
}