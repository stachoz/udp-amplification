#include <iostream>
#include <vector>
#include <utility>
#include <boost/asio.hpp>
#include <boost/array.hpp>

#include "ntp/NTPDecoder.h"
#include "ntp/NTPEncoder.h"


using boost::asio::ip::udp;

constexpr int TARGET_PORT = 123;
constexpr const char* TARGET_IP = "172.17.0.2";
constexpr int TIMEOUT_SECONDS = 2;

int main() {
    std::cout << "--- NTPv2 Mode 6 Scanner (Boost.Asio) ---" << std::endl;

    try {
        boost::asio::io_context io_context;
        udp::resolver resolver(io_context);
        udp::endpoint receiver_endpoint = *resolver.resolve(udp::v4(), TARGET_IP, std::to_string(TARGET_PORT)).begin();

        udp::socket socket(io_context);
        socket.open(udp::v4());

        std::cout << "[+] Encoding READVAR request..." << std::endl;
        std::vector<uint8_t> request = NTPEncoder::encode(1);

        std::cout << "[+] Sending " << request.size() << " bytes to " << receiver_endpoint << "..." << std::endl;
        socket.send_to(boost::asio::buffer(request), receiver_endpoint);

        std::vector<uint8_t> recv_buffer(2048);
        udp::endpoint sender_endpoint;

        boost::asio::steady_timer timer(io_context);
        timer.expires_after(std::chrono::seconds(TIMEOUT_SECONDS));

        bool received = false;
        std::size_t bytes_transferred = 0;

        socket.async_receive_from(
            boost::asio::buffer(recv_buffer), sender_endpoint,
            [&](const boost::system::error_code& error, std::size_t bytes) {
                if (!error) {
                    received = true;
                    bytes_transferred = bytes;
                    timer.cancel(); // Cancel timer if we got data
                } else if (error != boost::asio::error::operation_aborted) {
                    std::cerr << "[-] Receive error: " << error.message() << std::endl;
                }
            }
        );

        timer.async_wait([&](const boost::system::error_code& error) {
            if (!error) {
                socket.cancel(); // Cancel the receive operation
            }
        });

        std::cout << "[+] Waiting for response..." << std::endl;
        io_context.run();

        if (received) {
            std::cout << "[+] Received " << bytes_transferred << " bytes from " << sender_endpoint << std::endl;

            recv_buffer.resize(bytes_transferred);

            try {
                auto result = NTPDecoder::decode(recv_buffer);

                std::cout << "\n[SUCCESS] Response Decoded:" << std::endl;
                std::cout << "---------------------------" << std::endl;
                std::cout << "Version: " << (int)result.version << std::endl;
                std::cout << "Mode:    " << (int)result.mode << " (Expect 6)" << std::endl;
                std::cout << "Data:    " << result.data_string << std::endl;

                float amp = static_cast<float>(bytes_transferred) / static_cast<float>(request.size());
                std::cout << "\n[METRICS] Amplification Factor: " << amp << "x" << std::endl;

            } catch (const std::exception& e) {
                std::cerr << "[-] Decoding Failed: " << e.what() << std::endl;
            }
        } else {
            std::cout << "[-] Timeout: No response within " << TIMEOUT_SECONDS << " seconds." << std::endl;
        }

    } catch (std::exception& e) {
        std::cerr << "[-] Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}