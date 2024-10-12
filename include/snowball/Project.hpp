#pragma once
#include <thread>
#include <chrono>
#include "Shared.hpp"
#include "Server.hpp"

class Project {
public:
    Project(uint16_t port);

    void start();
private:
    Server _server;
};