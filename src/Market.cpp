#include <iostream>
#include <vector>
#include "snowball/Market.hpp"
#include "snowball/Utilities.hpp"

Market::Market() {
}

Market::~Market() = default;

ReturnCode Market::addPlayer(PlayerID playerID, std::string name) {
    return ReturnCode(0, "add", "add");
}

ReturnCode Market::startProject() {
    return ReturnCode(0, "Starting", "Starting");
}

ReturnCode Market::endProject() {
    return ReturnCode(0, "end", "end");
}
