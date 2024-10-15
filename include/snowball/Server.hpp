#pragma once
#include <unordered_map>
#include "nwk/Common.hpp"
#include "nwk/Message.hpp"
#include "snowball/Utilities.hpp"
#include "Shared.hpp"
#include "compute.pb.h"

class Manager;

class Server : public nwk::Server_Interface<CommandType> {
public:
    Server(uint16_t nPort);
protected:

    virtual void onMsg(std::shared_ptr<nwk::connection<CommandType>> client, nwk::msg<CommandType>& data) override;

    void handleCode(std::shared_ptr<nwk::connection<CommandType>> client, ReturnCode code);
    
    virtual void onClientDisconnect(std::shared_ptr<nwk::connection<CommandType>> client) override;

    virtual bool onClientConn(std::shared_ptr<nwk::connection<CommandType>> client) override;

public:

    virtual void onClientValidated(std::shared_ptr<nwk::connection<CommandType>> client) override;

    void sendTask(ClientID clientid, compute::TaskRequest& task);

    // Functions the Project can call to perform Server operations

    void sendStartMessage();

    // Only called by thread.
    void sendEndProjectMsg();

    void setManager(Manager* m);
public:

    bool has_started = false;
    bool project_end = false;
    std::unordered_map<ClientID, std::string> usertag;
    std::unordered_map<ClientID, std::shared_ptr<nwk::connection<CommandType>>> idclient;
    Manager* _manager;
};