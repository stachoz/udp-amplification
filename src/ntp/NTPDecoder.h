//
// Created by stachoz on 12/2/25.
//

#pragma once
#include <stdexcept>

#include "NTPMessagesStructure.h"

class NTPDecoder {
public:
    static NtpResponse decode(const std::vector<uint8_t>& buffer);
};
