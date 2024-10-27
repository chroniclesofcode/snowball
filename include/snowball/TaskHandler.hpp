#pragma once
#include <string>
#include "compute.pb.h"

class TaskHandler {
public:
    virtual ~TaskHandler() {}

    virtual std::string processTask(const std::string &input) = 0;
};