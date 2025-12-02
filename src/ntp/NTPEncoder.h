//
// Created by stachoz on 12/2/25.
//

#pragma once

#include <netinet/in.h>
#include "NTPMessagesStructure.h"

class NTPEncoder {
public:
    static std::vector<uint8_t> encode(uint16_t seqNum);
};
