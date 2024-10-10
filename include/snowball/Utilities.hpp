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
    TEST,
    TaskRequest,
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