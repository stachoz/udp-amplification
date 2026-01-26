#include <iostream>
#include <string>

#include "NetworkDriver.hpp"
#include "ntp/NtpCodec.hpp"

int main(int argc, char* argv[]) {
    const std::string target_ip = "172.17.0.2";

    std::cout << "--- Testing Mode 6 (readvar) ---" << std::endl;
    const auto rv_packet = NtpCodec::encode_readvar(1234);
    NetworkDriver::send_and_receive(target_ip, rv_packet, true);

    std::cout << "--- Testing Mode 7 (monlist) ---" << std::endl;
    const auto mon_packet = NtpCodec::encode_monlist();
    NetworkDriver::send_and_receive(target_ip, mon_packet, false);

    return 0;
}
