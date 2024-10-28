#pragma once
#include "nwk/Client.hpp"
#include "snowball/Shared.hpp"
#include "snowball/TaskRegistry.hpp"

#include "compute.pb.h"

class Client : public nwk::Client_Interface<CommandType> {
public:
    std::string username;

    void start(std::string inp_user);
private:
    void pingServer();

    void broadcastHello();

    void testSend();

    std::string processTask(std::string &encoded_task);

    // HELPERS

    void notifyUsername();

    // Parses the raw command string into the actual commands and sends them off
    void parseClientCommand(std::string command);

    // Receives messages from the server and displays the appropriate output
    void inline getClientMessages();

    // Static signal handler
    static void sigint_handler(int signal_num);

private:
    static Client* current_instance_;
    TaskRegistry registry_;
};