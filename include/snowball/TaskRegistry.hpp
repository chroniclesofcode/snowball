#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <atomic>
#include <mutex>
#include <future>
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
            _promises[type] = std::unordered_map<int32_t, std::promise<std::string>>();
            _pmtx[type] = std::make_shared<std::mutex>();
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

    std::future<std::string> getFuture(std::string task_type, int32_t seq_num) {
        auto it = _promises.find(task_type);
        if (it == _promises.end()) {
            std::cout << "ERROR, getFuture() not working for " << task_type << std::endl;
            return std::future<std::string>();
        }
        auto &mp = it->second;
        std::promise<std::string> to_fulfil;
        std::future<std::string> to_ret = to_fulfil.get_future();
        {
            std::lock_guard<std::mutex> lck(*_pmtx[task_type]);
            mp.insert({seq_num, std::move(to_fulfil)});
        }
        return to_ret;
    }

    void fulfilPromise(std::string task_type, int32_t seq_num, std::string pl) {
        auto it = _promises.find(task_type);
        if (it == _promises.end()) {
            std::cout << "ERROR, fulfilPromise() not working for " << task_type << std::endl;
            return;
        }
        auto &mp = it->second;
        {
            std::lock_guard<std::mutex> lck(*_pmtx[task_type]);
            mp[seq_num].set_value(pl);
            mp.erase(seq_num);
        }
    }
    
private:
    bool _is_sq = false;
    std::unordered_map<std::string, std::atomic<int32_t>> _seqnums;
    std::unordered_map<std::string, std::unordered_map<int32_t, std::promise<std::string>>> _promises;
    std::unordered_map<std::string, std::shared_ptr<std::mutex>> _pmtx;
    std::unordered_map<std::string, std::shared_ptr<TaskHandler>> _handlers;
};