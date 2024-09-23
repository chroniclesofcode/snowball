#pragma once
#include <unistd.h>
#include <string>
#include <cstdint>
#include <string>

using Money = int32_t;
using PlayerID = uint32_t;

enum class CommandType : uint32_t {
    ServerAccept,
    ServerDeny,
    ServerPing,
    MessageAll,
    ServerMessage,
    HelloMessage,
    Username,
    EndProject
};

int kbhit(void);

bool isNumeric(const std::string &str);

class ReturnCode {
public:
    ReturnCode() = default;
    ReturnCode(uint8_t c, std::string s, std::string bs = "");
    uint8_t code;
    std::string message;
    std::string broadcast_message;
};  