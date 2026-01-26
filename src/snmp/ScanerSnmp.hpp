#pragma once

#include <iostream>
#include "snmp/snmp.h"

class SnmpScanner {
public:
    void run_scan(char* start_ip, char* end_ip) {
        std::cout << "[SNMP] Uruchamiam modul SNMP..." << std::endl;
        
        int port = 161;
        
        std::cout << "[SNMP] Atakuje pojedynczy cel: " << start_ip << std::endl;
        
        int result = run_snmp_attack(start_ip, port);

        if (result == 0) {
            std::cout << "[SNMP] Zakonczono sukcesem." << std::endl;
        } else {
            std::cerr << "[SNMP] Blad podczas wysylania." << std::endl;
        }
    }
};