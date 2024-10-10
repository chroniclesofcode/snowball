#pragma once
#include <vector>
#include <list>
#include <string>
#include <random>
#include <unordered_map>
#include <algorithm>
#include "snowball/TaskRegistry.hpp"
#include "snowball/Utilities.hpp"

class Manager {
public:
    Manager();
    ~Manager();

    ReturnCode addPlayer(PlayerID playerID, std::string name);
    ReturnCode startProject();
    ReturnCode endProject();
private:
    TaskRegistry registry;
};