#pragma once
#include "snowball/Shared.hpp"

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
    void sendBuyOrder(const std::string stock, const int32_t quantity) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::BuyOrder;
        data << stock << quantity;
        send(data);
    }

    void sendSellOrder(const std::string stock, const int32_t quantity) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::SellOrder;
        data << stock << quantity;
        send(data);
    }

    void reportStock(const std::string stock) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::ReportStock;
        data << stock;
        send(data);
    }

    void influenceStock(const std::string stock, const int32_t magnitude) {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::Influence;
        data << stock << magnitude;
        send(data);
    }

    void getBalance() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::Balance;
        send(data);
    }

    void getStocks() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::GetStocks;
        send(data);
    }

    void getOwned() {
        nwk::msg<CommandType> data;
        data.header.id = CommandType::GetOwned;
        send(data);
    }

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

        if (split[0] == "buy") {
            if (split.size() != 3) {
                std::cout << "Command error. Usage: buy [STOCK] [QUANTITY]" << std::endl;
                return;
            } else if (!isNumeric(split[2])) {
                std::cout << "Command error. Last parameter of 'buy' must be numeric." << std::endl;
                return;
            }

            sendBuyOrder(std::move(split[1]), std::stoi(split[2]));

        } else if (split[0] == "sell") {
            if (split.size() != 3) {
                std::cout << "Command error. Usage: sell [STOCK] [QUANTITY]" << std::endl;
                return;
            } else if (!isNumeric(split[2])) {
                std::cout << "Command error. Last parameter of 'sell' must be numeric." << std::endl;
                return;
            }

            sendSellOrder(std::move(split[1]), std::stoi(split[2]));

        } else if (split[0] == "report") {
            if (split.size() != 2) {
                std::cout << "Command error. Usage: report [STOCK]" << std::endl;
                return;
            } 

            reportStock(std::move(split[1]));

        } else if (split[0] == "influence") {
            if (split.size() != 3) {
                std::cout << "Command error. Usage: influence [STOCK] [1,-1]" << std::endl;
                return;
            } else if (!isNumeric(split[2])) {
                std::cout << "Command error. Last parameter of 'influence' must be numeric." << std::endl;
                return;
            }

            influenceStock(std::move(split[1]), std::stoi(split[2]));

        } else if (split[0] == "balance") {
            getBalance();
        } else if (split[0] == "getstocks") {
            getStocks();
        } else if (split[0] == "getowned") {
            getOwned();
        } else if (split[0] == "ping") {
            pingServer();
        } else if (split[0] == "hello") {
            broadcastHello();
        } else if (split[0] == "help") {
            std::cout << "Possible commands: buy, sell, report, balance, getstocks, getowned, ping, hello, help. For more details, please consult README.md" << std::endl;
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
                case CommandType::EndProject: {
                    std::cout << "\nGAME ENDING...\n";
                    exit(0);
                    break;
                }
                default: {
                    break;
                }
            }
        }
    }
};