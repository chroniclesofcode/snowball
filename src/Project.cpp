#include "snowball/Project.hpp"

void Project::start() {
        _server.start();
        std::cout << "Waiting for players! When 2 players have joined, please type 'start' to begin the project." << std::endl;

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
                        std::cout << "Not enough players to start the project. Current number: " << numPlayers << std::endl;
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
        // Main loop
        std::thread timerRun([&]() {
            while (1) {
                std::chrono::seconds duration(15);
                std::this_thread::sleep_for(duration);
                _server.sendUpdateMsg();
            }
        });

        std::thread projectEnder([&]() {
            std::chrono::minutes duration(10);
            std::this_thread::sleep_for(duration);
            _server.sendEndProjectMsg();
        });

        while (!_server.project_end) {
            _server.update(-1, true);
        }
        // Join thread
        if (timerRun.joinable()) {
            timerRun.join();
        }
        if (projectEnder.joinable()) {
            projectEnder.join();
        }
    }