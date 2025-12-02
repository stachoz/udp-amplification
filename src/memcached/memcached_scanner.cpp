#include <iostream>
#include <sys/socket.h>     // socket() function
#include <netinet/in.h>     // Address structures
#include <unistd.h>         // close() function
#include <fcntl.h>          // For NON-BLOCKING mode
#include <arpa/inet.h>      // IP conversion (inet_addr)
#include <cstring>          // For memset, memcpy

int main() {
    std::cout << "[START] Attempting to open socket..." << std::endl;

    // -------------------------------------------------------------------------
    // STEP 1: Create a UDP Socket
    // -------------------------------------------------------------------------
    // AF_INET      = IPv4 protocol
    // SOCK_DGRAM   = UDP (User Datagram Protocol) - connectionless
    // IPPROTO_UDP  = Explicitly specifying UDP
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (sock < 0) {
        std::cerr << "[ERROR] System refused to create socket!" << std::endl;
        return 1;
    }
    std::cout << "[SUCCESS] Socket created. ID: " << sock << std::endl;

    // -------------------------------------------------------------------------
    // STEP 2: Enable Non-Blocking Mode
    // -------------------------------------------------------------------------
    // By default, sockets are "blocking". If we try to receive data and 
    // there is none, the program freezes. We don't want that.
    // We want to skip listening if there is no data and move on.
    
    int flags = fcntl(sock, F_GETFL, 0); // Get current settings
    if (flags == -1) {
        std::cerr << "[ERROR] Failed to get flags!" << std::endl;
        return 1;
    }

    // Add O_NONBLOCK flag to existing settings
    int result = fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    if (result == -1) {
        std::cerr << "[ERROR] Failed to set non-blocking mode!" << std::endl;
        return 1;
    }
    std::cout << "[SUCCESS] Non-blocking mode enabled." << std::endl;

    // -------------------------------------------------------------------------
    // STEP 3: Construct the Memcached UDP Packet
    // -------------------------------------------------------------------------
    // Memcached over UDP requires an 8-byte binary header before the text command.
    // Structure: [Header (8 bytes)] + [Command ("stats\r\n")]
    
    char message[15]; // 8 bytes header + 7 bytes command ("stats\r\n")
    
    // Clear memory (fill with zeros) to avoid sending garbage data
    memset(message, 0, sizeof(message)); 
    
    // --- Header Construction ---
    // Bytes 0-1: Request ID (random number to identify response). Let's use 1.
    message[0] = 0;
    message[1] = 1; 

    // Bytes 2-3: Sequence number (0 for simple request)
    // Bytes 4-5: Total Datagrams. MUST be 1 for a single packet request.
    message[4] = 0;
    message[5] = 1; // 0x0001
    
    // Bytes 6-7: Reserved (0)

    // --- Payload ---
    // Copy the text command "stats\r\n" starting at byte 8 (after header)
    memcpy(message + 8, "stats\r\n", 7);

    // Visual map of the packet in memory:
    // Index: [0][1] [2][3] [4][5] [6][7] [8][9][10][11][12][13][14]
    // Value: [ID=1] [Seq=0][N=1 ] [Rsvd] [s][t][a ][t ][s ][\r][\n]

    // -------------------------------------------------------------------------
    // STEP 4: Prepare IP Range (The "Math" Part)
    // -------------------------------------------------------------------------
    const char* start_ip_str = "172.20.0.2";
    const char* end_ip_str = "172.20.0.8";

    // 1. inet_addr: Converts string "172.17.0.2" to raw binary network number.
    // 2. ntohl (Network To Host Long): Reverses byte order (Endianness).
    //    Network uses Big Endian, CPU uses Little Endian.
    //    We need Little Endian to perform math (like +1) correctly.
    uint32_t start_ip = ntohl(inet_addr(start_ip_str));
    uint32_t end_ip   = ntohl(inet_addr(end_ip_str));

    std::cout << "[ACTION] Starting scan from " << start_ip_str 
              << " to " << end_ip_str << "..." << std::endl;

    // Loop through IPs as if they were simple integers
    for (uint32_t current_ip = start_ip; current_ip <= end_ip; ++current_ip) {
        
        struct sockaddr_in current_target;
        memset(&current_target, 0, sizeof(current_target));
        current_target.sin_family = AF_INET;
        current_target.sin_port = htons(11211); // Host TO Network Short (port 11211)
        
        // Convert the IP back to Network Byte Order (Big Endian) for transmission
        current_target.sin_addr.s_addr = htonl(current_ip);

        // Print only the last byte for readability (using bitwise AND)
        std::cout << " -> Scanning IP ending in ." << (current_ip & 0xFF) << std::endl;

        // Send the packet
        int sent = sendto(sock, message, 15, 0, 
                          (struct sockaddr *)&current_target, sizeof(current_target));

        if (sent < 0) {
            std::cerr << "[ERROR] Failed to send packet." << std::endl;
        }

        // Small pause to avoid flooding the network instantly
        // usleep(100000); // 100ms
    }
    
    std::cout << "[INFO] Packets sent. Waiting for responses..." << std::endl;
    
    // -------------------------------------------------------------------------
    // STEP 5: Receive Responses
    // -------------------------------------------------------------------------
    char buffer[65535]; // Max UDP packet size
    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);

    int timeout_seconds = 5;       // Wait max 5 sec
    int sleep_ms = 100;            // Check every 100ms (0.1s)

    // If we wait 5s, and sleep for 0.1s, loop has to run 50 times
    int max_loops = (timeout_seconds * 1000) / sleep_ms;
    
    // We loop for a while to catch delayed responses
    for (int i = 0; i < max_loops; i++) {
        
        // Inner loop: Drain the socket buffer completely
        while (true) {
            int received = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                                   (struct sockaddr *)&sender, &sender_len);
            
            if (received < 0) {
                // No data available right now (normal in non-blocking mode)
                break; 
            }

            // Data received!
            buffer[received] = '\0'; // Null-terminate just in case
            
            std::cout << "\n[!!!] RESPONSE FROM SERVER " 
                      << inet_ntoa(sender.sin_addr) << " [!!!]" << std::endl;
            std::cout << "Size: " << received << " bytes." << std::endl;

            // Skip the first 8 bytes (binary header) to print human-readable text
            if (received > 8) {
                 std::cout << "Content:\n" << (buffer + 8) << std::endl;
            }
        }
        
        // Print a dot to show the user the program is still alive
        std::cout << "." << std::flush;
        usleep(sleep_ms * 1000); // Wait sleep_ms before checking again
    }
    
    std::cout << "\n[INFO] Listening finished." << std::endl;
    close(sock);
    return 0;
}