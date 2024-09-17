#pragma once
#include <thread>
#include <chrono>
#include "Shared.hpp"
#include "snowball/Utilities.hpp"

class Project {
public:
    Project(uint16_t port) : _server{port} { }

    void start();

private:
    Server _server; // contains a market
};