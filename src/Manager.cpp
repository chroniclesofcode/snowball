#include <iostream>
#include <vector>
#include "snowball/Manager.hpp"
#include "snowball/Utilities.hpp"
#include "snowball/Server.hpp"

Manager::Manager(Server &s) : _server{s} {}

Manager::~Manager() = default;

ReturnCode Manager::addPlayer(PlayerID playerID, std::string name) {
    return ReturnCode(0);
}

ReturnCode Manager::startProject() {
    std::cout << "holy smokes... project started!" << std::endl;
    return ReturnCode(0);
}

ReturnCode Manager::endProject() {
    return ReturnCode(0);
}

void Manager::sendExample() {

}
