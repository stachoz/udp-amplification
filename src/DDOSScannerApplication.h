#pragma once
#include <string>
#include <getopt.h>
#include <iostream>
#include <memory>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdexcept>

#include "DDOSScannerLogic.h"

class DDOSScannerApplication {
public:
    DDOSScannerApplication() = default;

    int run(int argc, char* argv[]);

private:
    static void print_usage(const char* prog_name);

    std::unique_ptr<DDOSScannerLogic> scanner_logic;
};

