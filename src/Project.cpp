#include "snowball/Project.hpp"
#include "snowball/Server.hpp"
#include "snowball/Manager.hpp"
#include "MainFunction.hpp"

Project::Project(uint16_t port) : server_{port} {}

void Project::start() {
        server_.start();
        Manager* manager = new ProjectImpl(&server_);
        server_.setManager(manager);
        std::cout << "Waiting for volunteers to join the project! When volunteers have joined, please type 'start' to begin the project." << std::endl;

        constexpr int MIN_PLAYERS = 1;

        while (!server_.has_started) {
            if (kbhit()) {
                std::string command;
                std::cin >> command;
                // Note '::' means global namespace, we are taking this from ctype
                std::transform(command.begin(), command.end(), command.begin(), ::tolower);
                if (command == "start") {
                    auto numPlayers = server_.getNumberOfConnections();
                    if (numPlayers < MIN_PLAYERS) {
                        std::cout << "No volunteers to start the project." << std::endl;
                    } else {
                        std::cout << "Project has started!" << std::endl;
                        server_.has_started = true;
                        server_.sendStartMessage();
                    }
                } else {
                    std::cout << "Error: Invalid Command\n";
                }
            }
            server_.update(-1, false); // false means we don't block until a message
        }

        auto managerInit = [&]() {
            manager->_startProject();
        };

        std::thread managerStart(managerInit);

        while (!server_.project_end) {
            // block until message
            server_.update(-1, true);
        }

        if (managerStart.joinable()) managerStart.join();
        delete manager;
    }