#pragma once
#include <vector>
#include <list>
#include <string>
#include <random>
#include <unordered_map>
#include <algorithm>
#include "snowball/TaskRegistry.hpp"
#include "snowball/Utilities.hpp"

class Server;

class Manager {
public:
    Manager(Server &s);
    ~Manager();

    ReturnCode addPlayer(PlayerID playerID, std::string name);
    ReturnCode startProject();
    ReturnCode endProject();
    void sendExample();
private:
    Server& _server;
};