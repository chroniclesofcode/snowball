#pragma once
#include "snowball/Shared.hpp"
#include "snowball/TaskRegistry.hpp"

#include "compute.pb.h"

class Client : public nwk::Client_Interface<CommandType> {
public:
    std::string username;

    void start(std::string inp_user) {
        username = inp_user;
        bool qflag = false;
        while (!qflag) {
            std::string command;
            if (kbhit()) {
                std::getline(std::cin, command);
                std::transform(command.begin(), command.end(), command.begin(), ::tolower);
                parseClientCommand(std::move(command));
            }
            if (isConnected()) {
                getClientMessages();
            } else {
                std::cout << "Server down!" << std::endl;
                qflag = true;
            }
        }
    }
private:
    void pingServer() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ServerPing;
        using namespace std::chrono;
        system_clock::time_point timeNow = system_clock::now();
        data << timeNow;
        send(data);
    }

    void broadcastHello() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::HelloMessage;
        send(data);
    }

    void testSend() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::TEST;
        send(data);
    }

    void sendExample() {
        compute::StringList request;
        request.add_stuff("yoyo whats up");
        request.add_stuff("farewell my friend...");
        request.add_stuff("no distractions");
        std::string ser;
        if (!request.SerializeToString(&ser)) {
            std::cout << "ERROR Serializing\n";
        }
        nwk::msg<CommandType> data;
        data.header.id = CommandType::TEST;
        data << ser;
        send(data);
    }

    // HELPERS

    void notifyUsername() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::Username;
        data << username;
        send(data);
    }

    // Parses the raw command string into the actual commands and sends them off
    void parseClientCommand(std::string command) {
        if (command == "") {
            return;
        } 
        std::istringstream iss(command);
        std::vector<std::string> split;
        std::string tmp;
        while (iss >> tmp) {
            split.push_back(tmp);
        }
        if (split.empty()) return;

        if (split[0] == "ping") {
            pingServer();
        } else if (split[0] == "hello") {
            broadcastHello();
        } else if (split[0] == "help") {
            std::cout << "Possible commands: ping, hello, help. For more details, please consult README.md" << std::endl;
        } else if (split[0] == "test") {
            testSend();
        } else {
            std::cout << "Command not found. Please enter a valid command or type 'help' for all possible commands." << std::endl;
        }
    }

    // Receives messages from the server and displays the appropriate output
    void inline getClientMessages() {
        if (!get_qIn().empty()) {
            nwk::owned_msg<CommandType> data;
            get_qIn().pop(data);
            auto dmsg = data.message;
            switch (dmsg.header.id) {
                case CommandType::ServerAccept: {
                    std::cout << "Server Accepted Connection" << std::endl;
                    break;
                }
                case CommandType::ServerPing: {
                    using namespace std::chrono;
                    system_clock::time_point timeNow = system_clock::now();
                    system_clock::time_point timeThen;
                    dmsg >> timeThen;
                    std::cout << "Ping took: " << duration<double>(timeNow - timeThen).count() << std::endl;
                    break;
                }
                case CommandType::ServerMessage: {
                    std::string display;
                    dmsg >> display;
                    std::cout << display << std::endl;
                    break;
                }
                case CommandType::HelloMessage: {
                    std::string clientName;
                    dmsg >> clientName;
                    std::cout << "Hello from [" << clientName << "]" << std::endl;
                    break;
                }
                case CommandType::Username: {
                    notifyUsername();
                    break;
                }
                case CommandType::TaskRequest: {
                    std::cout << "Received Task...!" << std::endl;
                    std::string encoded_task;
                    dmsg >> encoded_task;
                    compute::TaskRequest req;
                    req.ParseFromString(encoded_task);

                    // We don't know the type - it depends on what the actual request
                    // is... We need some sort of registry to instantiate the messages
                    // dynamically based on the task_type of the taskrequest.
                    // Currently, we force the PM to parse the string themselves using
                    // our helper functions.
                    std::string pl = req.payload();
                    std::string encoded_result = _registry.getHandler(req.task_type())->execute(pl);
                    
                    req.set_payload(encoded_result);
                    std::string encoded_request;
                    req.SerializeToString(&encoded_request);

                    nwk::msg<CommandType> data;
                    data.header.id = CommandType::CompletedTask;
                    data << encoded_request;
                    send(data);
                    break;
                }
                case CommandType::EndProject: {
                    std::cout << "\nPROJECT ENDING...\n";
                    exit(0);
                    break;
                }
                default: {
                    break;
                }
            }
        }
    }
private:
    TaskRegistry _registry;
};