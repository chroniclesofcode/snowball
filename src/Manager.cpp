#include <iostream>
#include <vector>
#include "snowball/Manager.hpp"
#include "snowball/Utilities.hpp"

Manager::Manager() {
}

Manager::~Manager() = default;

ReturnCode Manager::addClient(ClientID id, std::string name) {
    return ReturnCode(0);
}

ReturnCode Manager::startProject() {
    return ReturnCode(0);
}

ReturnCode Manager::endProject() {
    return ReturnCode(0);
}

void Manager::sendExample() {
    
}
