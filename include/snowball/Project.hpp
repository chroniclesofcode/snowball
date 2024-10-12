#pragma once
#include <thread>
#include <chrono>
#include "Shared.hpp"
#include "snowball/Utilities.hpp"
#include "Server.hpp"

class Server;

class Project {
public:
    Project(uint16_t port) : _server{port} { }

    void start();
private:
    Server _server;
};