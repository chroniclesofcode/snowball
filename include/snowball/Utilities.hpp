#pragma once
#include <unistd.h>
#include <string>
#include <cstdint>
#include <string>
#include <map>

using SequenceID = uint32_t;
using ClientID = uint32_t;


enum class CommandType : uint32_t {
    ServerAccept,
    ServerDeny,
    ServerPing,
    MessageAll,
    ServerMessage,
    HelloMessage,
    TEST,
    RequestTask,
    CompletedTask,
    Username,
    EndProject
};

int kbhit(void);

bool isNumeric(const std::string &str);

class ReturnCode {
public:
    ReturnCode() = default;
    ReturnCode(uint8_t c);
    uint8_t code = 0;
};  