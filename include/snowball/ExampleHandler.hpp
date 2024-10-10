#pragma once
#include <iostream>

class ExampleHandler : public TaskHandler {
    void execute() {
        std::cout << "For some reason this ran!" << std::endl;
    }
};
