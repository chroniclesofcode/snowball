#include "snowball/Server.hpp"
#include "snowball/Manager.hpp"
#include "snowball/Logger.hpp"
#include "snowball/Utilities.hpp"

Server::Server(uint16_t nPort) : nwk::Server_Interface<CommandType>(nPort) {}

void Server::onMsg(std::shared_ptr<nwk::connection<CommandType>> client, nwk::msg<CommandType>& data) {
    // Only allow username setting + view to go through before the project starts
    if (!has_started && data.header.id != CommandType::Username) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ServerMessage;
        data << "You cannot issue commands before the project has started. Please wait for the host to start.";
        client->send(data);
        return;
    }
    ClientID clientid = 0;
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
            idclient[client->getId()] = client;
            usertag[client->getId()] = std::move(username);
            std::string uname = usertag[client->getId()];
            handleCode(client, _manager->_addClient(client->getId(), uname));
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
            task.set_sequence_num(50);
            task.set_payload(ser);
            task.SerializeToString(&to_send);

            nwk::msg<CommandType> tmp;
            tmp.header.id = CommandType::RequestTask;
            tmp << to_send;
            client->send(tmp);
            break;
        }
        case CommandType::CompletedTask : {
            std::string task;
            data >> task;
            compute::TaskRequest result;
            result.ParseFromString(task);

            //manager->pushTaskIn(result);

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
            handleCode(nullptr, _manager->_endProject());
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

void Server::handleCode(std::shared_ptr<nwk::connection<CommandType>> client, ReturnCode code) {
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

void Server::onClientDisconnect(std::shared_ptr<nwk::connection<CommandType>> client) {
    std::cout << "Removing Client ID: [" << client->getId() << "]\n";
}

bool Server::onClientConn(std::shared_ptr<nwk::connection<CommandType>> client) {
    nwk::msg<CommandType> data;
    data.header.id = CommandType::ServerAccept;
    client->send(data);
    return true;
}


void Server::onClientValidated(std::shared_ptr<nwk::connection<CommandType>> client) {
    nwk::msg<CommandType> data;
    data.header.id = CommandType::Username;
    client->send(data);
}

void Server::sendTask(ClientID clientid, compute::TaskRequest& task) {
    std::string to_send;
    task.SerializeToString(&to_send);

    nwk::msg<CommandType> tmp;
    tmp.header.id = CommandType::RequestTask;
    tmp << to_send;
    // send user the task
    auto it = idclient.find(clientid);
    if (it != idclient.end()) {
        LOGGER("Sending to: " + usertag[clientid]);
        it->second->send(tmp);
    } else {
        LOGGER("Could not find " + usertag[clientid] + " to send to.");
    }
}

// Functions the Project can call to perform Server operations

void Server::sendStartMessage() {
    nwk::msg<CommandType> data;
    data.header.id = CommandType::ServerMessage;
    data << "Project has started.\n"; // this will get memcpy-ed
    msgBroadcast(data, nullptr);
}

// Only called by thread.
void Server::sendEndProjectMsg() {
    nwk::owned_msg<CommandType> data;
    data.message.header.id = CommandType::EndProject;
    m_qIn.push(data);
}

void Server::setManager(Manager* m) {
    _manager = m;
}