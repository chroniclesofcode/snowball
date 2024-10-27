#pragma once
#include <string>
#include "snowball/TaskHandler.hpp"
#include "compute.pb.h"

template<typename RequestT, typename ResponseT>
class TaskHandlerT : public TaskHandler {
public:

    virtual ~TaskHandlerT() {}

    std::string processTask(const std::string &input) override {
        RequestT req;
        if (!req.ParseFromString(input)) {
            std::cout << "Failed to parse input string" << std::endl;
            return "";
        }

        ResponseT res = execute(req);

        std::string response;
        if (!res.SerializeToString(&response)) {
            std::cout << "Failed to serialize output string" << std::endl;
            return "";
        }
        return response;
    }

protected:
    virtual ResponseT execute(const RequestT& task) = 0;
};