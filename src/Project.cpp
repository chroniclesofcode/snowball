#include "snowball/Project.hpp"
#include "snowball/Server.hpp"
#include "snowball/Manager.hpp"
#include "MainFunction.hpp"

Project::Project(uint16_t port) : _server{port} {}

void Project::start() {
        _server.start();
        Manager* manager = new ProjectImpl(&_server);
        _server.setManager(manager);
        std::cout << "Waiting for volunteers to join the project! When volunteers have joined, please type 'start' to begin the project." << std::endl;

        constexpr int MIN_PLAYERS = 1;

        while (!_server.has_started) {
            if (kbhit()) {
                std::string command;
                std::cin >> command;
                // Note '::' means global namespace, we are taking this from ctype
                std::transform(command.begin(), command.end(), command.begin(), ::tolower);
                if (command == "start") {
                    auto numPlayers = _server.getNumberOfConnections();
                    if (numPlayers < MIN_PLAYERS) {
                        std::cout << "No volunteers to start the project." << std::endl;
                    } else {
                        std::cout << "Project has started!" << std::endl;
                        _server.has_started = true;
                        _server.sendStartMessage();
                    }
                } else {
                    std::cout << "Error: Invalid Command\n";
                }
            }
            _server.update(-1, false); // false means we don't block until a message
        }

        auto managerInit = [&]() {
            manager->_startProject();
        };

        std::thread managerStart(managerInit);

        while (!_server.project_end) {
            // block until message
            _server.update(-1, true);
        }

        if (managerStart.joinable()) managerStart.join();
        delete manager;
    }