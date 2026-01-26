#include "DDOSScannerApplication.h"

int DDOSScannerApplication::run(int argc, char *argv[]) {
    std::string start_ip_str, end_ip_str;

    constexpr option long_options[] = {
        {"start", required_argument, 0, 's'},
        {"end",   required_argument, 0, 'e'},
        {"help",  no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };

    int opt;
    int option_index = 0;

    optind = 1;

    while ((opt = getopt_long(argc, argv, "s:e:h", long_options, &option_index)) != -1) {
        switch (opt) {
            case 's': start_ip_str = optarg; break;
            case 'e': end_ip_str = optarg;   break;
            case 'h': print_usage(argv[0]);  return 0;
            default:  print_usage(argv[0]);  return 1;
        }
    }

    if (start_ip_str.empty() || end_ip_str.empty()) {
        std::cerr << "Error: Both start and end IP addresses are required.\n";
        print_usage(argv[0]);
        return 1;
    }

    scanner_logic = std::make_unique<DDOSScannerLogic>(start_ip_str, end_ip_str);
    scanner_logic->scan();

    return 0;
}

void DDOSScannerApplication::print_usage(const char *prog_name) {
    std::cout << "Usage: " << prog_name << " -s <start_ip> -e <end_ip>\n";
}
