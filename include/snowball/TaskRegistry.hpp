#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <atomic>
#include "snowball/TaskHandler.hpp"

class TaskRegistry {
public:
    TaskRegistry(bool is_sq = false) : _is_sq{is_sq} {
        init();
    }

    void init(); // implemented in cpp file

    void registerTask(const std::string &type, std::shared_ptr<TaskHandler> task) {
        if (_is_sq) {
            _seqnums[type] = 1;
        } else {
            _handlers[type] = task;
        }
    }

    int32_t getSeqNumIncrement(const std::string &type) {
        auto it = _seqnums.find(type);
        if (it == _seqnums.end())
            return 0;
        int32_t bf = it->second.fetch_add(1);
        return bf;
    }

    std::shared_ptr<TaskHandler> getHandler(const std::string &type) {
        auto it = _handlers.find(type);
        if (it == _handlers.end()) return nullptr;
        return it->second;
    }
    
private:
    bool _is_sq = false;
    std::unordered_map<std::string, std::atomic<int32_t>> _seqnums;
    std::unordered_map<std::string, std::shared_ptr<TaskHandler>> _handlers;
};