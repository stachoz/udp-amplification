#include <iostream>

//#include "MemcachedScanner.hpp"
#include "snmp/SnmpScanner.hpp"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uzycie: " << argv[0] << " <START_IP> <END_IP>" << std::endl;
        return 1;
    }

    std::cout << "ROZPOCZYNANIE MULTI-SKANOWANIA\n";
    std::cout << "Cel: " << argv[1] << " -> " << argv[2] << "\n";

    // MODUŁ 1: MEMCACHED
    // {
    //     MemcachedScanner memcached;
    //     memcached.run_scan(argv[1], argv[2]);
    // } 

    // MODUŁ 2: SNMP
    {
        SnmpScanner snmp;
        snmp.run_scan(argv[1], argv[2]); 
    }

    std::cout << "\nKONIEC WSZYSTKICH SKANOW" << std::endl;
    return 0;
}