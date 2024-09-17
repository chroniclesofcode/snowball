#pragma once
#include <unordered_map>
#include "nwk/Common.hpp"
#include "nwk/Message.hpp"
#include "snowball/Market.hpp"
#include "Shared.hpp"

class Server : public nwk::Server_Interface<CommandType> {
public:
    Server(uint16_t nPort) : nwk::Server_Interface<CommandType>(nPort) {
    }
protected:

    virtual void onMsg(std::shared_ptr<nwk::connection<CommandType>> client, nwk::msg<CommandType>& data) override {
        // Only allow username setting + view to go through before the project starts
        if (!has_started && data.header.id != CommandType::Username && data.header.id != CommandType::NotifyView) {
            nwk::msg<CommandType> data;
            data.header.id = CommandType::ServerMessage;
            data << "You cannot issue commands before the project has started. Please wait for the host to start.";
            client->send(data);
            return;
        }
        int32_t quantity; 
        std::string stock;
        uint32_t clientid = 0;
        if (client != nullptr) {
            clientid = client->getId();
        }
        switch (data.header.id) {
            case CommandType::BuyOrder : {
                data >> quantity >> stock;
                std::cout << "[" << usertag[clientid] << "]: BUY " << stock << " " << quantity << std::endl;
                std::transform(stock.begin(), stock.end(), stock.begin(), ::toupper);
                handleCode(client, _market.buyStock(clientid, std::move(stock), quantity));
                break;
            }
            case CommandType::SellOrder : {
                data >> quantity >> stock;
                std::cout << "[" << usertag[clientid] << "]: SELL " << stock << " " << quantity << std::endl;
                std::transform(stock.begin(), stock.end(), stock.begin(), ::toupper);
                handleCode(client, _market.sellStock(clientid, std::move(stock), quantity));
                break;
            }
            case CommandType::ReportStock : {
                data >> stock;
                std::cout << "[" << usertag[clientid] << "]: REPORT " << stock << std::endl;
                std::transform(stock.begin(), stock.end(), stock.begin(), ::toupper);
                handleCode(client, _market.reportPlayer(clientid, std::move(stock)));
                break;
            }
            case CommandType::Influence : {
                int32_t magnitude;
                data >> magnitude >> stock;
                std::cout << "[" << usertag[clientid] << "]: INFLUENCE " << stock << " " << magnitude << std::endl;
                std::transform(stock.begin(), stock.end(), stock.begin(), ::toupper);
                handleCode(client, _market.influenceMarket(clientid, std::move(stock), magnitude));
                break;
            }
            case CommandType::Balance : {
                std::cout << "[" << usertag[clientid] << "]: BALANCE" << std::endl;
                handleCode(client, _market.getBalance(clientid));
                break;
            }
            case CommandType::GetStocks : {
                std::cout << "[" << usertag[clientid] << "]: GET STOCKS" << std::endl;
                handleCode(client, _market.getStocks(clientid));
                break;
            }
            case CommandType::GetOwned : {
                std::cout << "[" << usertag[clientid] << "]: GET OWNED" << std::endl;
                handleCode(client, _market.getCompaniesOwned(clientid));
                break;
            }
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
            case CommandType::MarketUpdate : {
                std::cout << "[SERVER] MARKET UPDATE" << std::endl;
                _market.updateMarket();
                std::cout << "[SERVER] DISPLAY VIEW" << std::endl;
                viewBroadcast(_market.getMarket());
                break;
            }
            case CommandType::Username : {
                std::string username;
                data >> username;
                std::cout << "[" << client->getId() << "] JOINED AS [" << username << "]" << std::endl;
                usertag[client->getId()] = std::move(username);
                std::string uname = usertag[client->getId()];
                handleCode(client, _market.addPlayer(client->getId(), uname));
                break;
            }
            case CommandType::NotifyView : {
                std::cout << "[" << client->getId() << "] VIEW CONNECT" << std::endl;
                is_view[client->getId()] = 1;
                break;
            }
            case CommandType::EndProject : {
                std::cout << "[SERVER] GAME END" << std::endl;
                std::string res = "- - - - GAME END - - - -\nCalculating results...\n";
                nwk::msg<CommandType> data;
                data.header.id = CommandType::ServerMessage;
                data << res;
                msgBroadcast(data, is_view);
                handleCode(nullptr, _market.endProject());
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

    void viewBroadcast(std::vector<Stock> stocks) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::DisplayView;
        std::string res = "\n";
        int ct = 0;
        while (ct < stocks.size()) {
            for (int i = 0; i < 4; i++) {
                if (ct+i < stocks.size()) {
                    res += stocks[ct+i].name;
                    res += std::string(std::max(8 - (int)stocks[ct+i].name.size(), 0), ' ');
                }
            }
            res += "\n";
            for (int i = 0; i < 4; i++) {
                if (ct+i < stocks.size()) {
                    std::string num = std::to_string(stocks[ct+i].price);
                    res += num;
                    res += std::string(std::max(8 - (int)num.size(), 0), ' ');
                }
            }
            res += "\n\n";
            ct += 4;
        }
        res += "\n";
        data << res;
        bool invalid = false;
        for (auto &client : m_dqConn) {
            if (client && client->isConnected()) {
                if (is_view[client->getId()]) {
                    client->send(data);
                }
            } else {
                onClientDisconnect(client);
                client.reset();
                invalid = true;
            }
        }
        if (invalid) {
            // Erases all nullptrs since we did client.reset() in main loop for invalids
            m_dqConn.erase(
                std::remove(m_dqConn.begin(), m_dqConn.end(), nullptr), m_dqConn.end());
        }
    }

public:

    virtual void onClientValidated(std::shared_ptr<nwk::connection<CommandType>> client) override {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::Username;
        client->send(data);
    }

    // Functions the Project can call to perform Server operations

    void sendStartMessage() {
        _market.startProject();
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ServerMessage;
        data << "9AM: The market has opened. You may now begin trading."; // this will get memcpy-ed
        msgBroadcast(data, is_view);
        viewBroadcast(_market.getMarket());
    }

    // This function should ONLY be called by the thread that has the timer.
    // It will use the incoming messages queue. This is an EXCEPTION, to enable
    // blocking and a more efficient singlethreaded market.
    void sendUpdateMsg() {
        nwk::owned_msg<CommandType> data;
        data.message.header.id = CommandType::MarketUpdate;
        m_qIn.push(data);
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
    std::unordered_map<uint32_t, uint8_t> is_view;

    // Market
    Market _market;
};