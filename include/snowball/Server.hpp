#pragma once
#include <unordered_map>
#include "nwk/Common.hpp"
#include "nwk/Message.hpp"
#include "snowball/Manager.hpp"
#include "Shared.hpp"

#include "compute.pb.h"

class Server : public nwk::Server_Interface<CommandType> {
public:
    Server(uint16_t nPort) : nwk::Server_Interface<CommandType>(nPort) {
    }
protected:

    virtual void onMsg(std::shared_ptr<nwk::connection<CommandType>> client, nwk::msg<CommandType>& data) override {
        // Only allow username setting + view to go through before the project starts
        if (!has_started && data.header.id != CommandType::Username) {
            nwk::msg<CommandType> data;
            data.header.id = CommandType::ServerMessage;
            data << "You cannot issue commands before the project has started. Please wait for the host to start.";
            client->send(data);
            return;
        }
        uint32_t clientid = 0;
        if (client != nullptr) {
            clientid = client->getId();
        }
        switch (data.header.id) {
            case CommandType::ServerPing : {
                std::cout << "[" << usertag[clientid] << "]: SERVER PING" << std::endl;
                client->send(data);
                break;
            }
            case CommandType::HelloMessage : {
                std::cout << "[" << usertag[clientid] << "]: HELLO MESSAGE" << std::endl;
                nwk::msg<CommandType> data;
                data.header.id = CommandType::HelloMessage;
                data << usertag[clientid];
                msgBroadcast(data, client);
                break;
            }
            case CommandType::Username : {
                std::string username;
                data >> username;
                std::cout << "[" << client->getId() << "] JOINED AS [" << username << "]" << std::endl;
                usertag[client->getId()] = std::move(username);
                std::string uname = usertag[client->getId()];
                handleCode(client, _manager.addClient(client->getId(), uname));
                break;
            }
            case CommandType::TEST : {
                compute::ExampleTask example;
                example.set_num1(34);
                example.set_num2(69);

                std::string ser, to_send;
                example.SerializeToString(&ser);

                compute::TaskRequest task;
                task.set_task_type("test");
                task.set_payload(ser);
                task.SerializeToString(&to_send);

                nwk::msg<CommandType> tmp;
                tmp.header.id = CommandType::TaskRequest;
                tmp << to_send;
                client->send(tmp);
                break;
            }
            case CommandType::CompletedTask : {
                std::string task;
                data >> task;
                compute::TaskRequest result;
                result.ParseFromString(task);

                // TO FIX:
                // Needs to be more generic, not a StringList, but a message
                // then, using the task_type (registered), extract the return class 
                // and give it back to the project manager's combine() function.
                std::string pl = result.payload();
                compute::StringList deser;
                deser.ParseFromString(pl);
                std::cout << "[" << usertag[clientid] << "]:";
                for (int i = 0; i < deser.stuff_size(); i++) {
                    std::cout << "\"" << deser.stuff(i) << "\" ";
                }
                std::cout << std::endl;
                break;
            }
            case CommandType::EndProject : {
                std::cout << "[SERVER] PROJECT END" << std::endl;
                std::string res = "- - - - PROJECT END - - - -\n";
                nwk::msg<CommandType> data;
                data.header.id = CommandType::ServerMessage;
                data << res;
                msgBroadcast(data, nullptr);
                handleCode(nullptr, _manager.endProject());
                project_end = true;
                nwk::msg<CommandType> endMsg;
                endMsg.header.id = CommandType::EndProject;
                msgBroadcast(endMsg, nullptr);
                break;
            }
            default: {
                break;
            }
        }
    }

    void handleCode(std::shared_ptr<nwk::connection<CommandType>> client, ReturnCode code) {
        /*
        if (code.message.size() > 0) {
            nwk::msg<CommandType> data;
            data.header.id = CommandType::ServerMessage;
            data << code.message;
            client->send(data);
        }
        if (code.broadcast_message.size() > 0) {
            nwk::msg<CommandType> data;
            data.header.id = CommandType::ServerMessage;
            data << code.broadcast_message;
            msgBroadcast(data, client);
        }
        */
        return;
    }
    
    virtual void onClientDisconnect(std::shared_ptr<nwk::connection<CommandType>> client) override {
        std::cout << "Removing Client ID: [" << client->getId() << "]\n";
    }

    virtual bool onClientConn(std::shared_ptr<nwk::connection<CommandType>> client) override {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ServerAccept;
        client->send(data);
        return true;
    }

public:

    virtual void onClientValidated(std::shared_ptr<nwk::connection<CommandType>> client) override {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::Username;
        client->send(data);
    }

    // Functions the Project can call to perform Server operations

    void sendStartMessage() {
        _manager.startProject();
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ServerMessage;
        data << "Project has started.\n"; // this will get memcpy-ed
        msgBroadcast(data, nullptr);
    }

    // Only called by thread.
    void sendEndProjectMsg() {
        nwk::owned_msg<CommandType> data;
        data.message.header.id = CommandType::EndProject;
        m_qIn.push(data);
    }

    bool has_started = false;
    bool project_end = false;
    std::unordered_map<uint32_t, std::string> usertag;

    // Manager
    Manager _manager;
};