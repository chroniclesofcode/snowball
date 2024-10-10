#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "snowball/TaskHandler.hpp"
#include "snowball/ExampleHandler.hpp"

class TaskRegistry {
public:
    TaskRegistry() {
        registerTask("test", std::make_shared<ExampleHandler>());
    }

    void registerTask(const std::string &type, std::shared_ptr<TaskHandler> task) {
        handlers[type] = task;
    }
    std::shared_ptr<TaskHandler> getHandler(const std::string &type) {
        auto it = handlers.find(type);
        if (it == handlers.end()) return nullptr;
        return it->second;
    }
    std::unordered_map<std::string, std::shared_ptr<TaskHandler>> handlers;
};