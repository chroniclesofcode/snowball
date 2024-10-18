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
    TaskRegistry(bool is_sq = false) : is_sq_{is_sq} {
        init();
    }

    void init(); // implemented in cpp file

    void registerTask(const std::string &type, std::shared_ptr<TaskHandler> task) {
        if (is_sq_) {
            seqnums_[type] = 1;
            promises_[type] = std::unordered_map<int32_t, std::promise<std::string>>();
            pmtx_[type] = std::make_shared<std::mutex>();
        } else {
            handlers_[type] = task;
        }
    }

    int32_t getSeqNumIncrement(const std::string &type) {
        auto it = seqnums_.find(type);
        if (it == seqnums_.end())
            return 0;
        int32_t bf = it->second.fetch_add(1);
        return bf;
    }

    std::shared_ptr<TaskHandler> getHandler(const std::string &type) {
        auto it = handlers_.find(type);
        if (it == handlers_.end()) return nullptr;
        return it->second;
    }

    std::future<std::string> getFuture(std::string task_type, int32_t seq_num) {
        auto it = promises_.find(task_type);
        if (it == promises_.end()) {
            std::cout << "ERROR, getFuture() not working for " << task_type << std::endl;
            return std::future<std::string>();
        }
        auto &mp = it->second;
        std::promise<std::string> to_fulfil;
        std::future<std::string> to_ret = to_fulfil.get_future();
        {
            std::lock_guard<std::mutex> lck(*pmtx_[task_type]);
            mp.insert({seq_num, std::move(to_fulfil)});
        }
        return to_ret;
    }

    void fulfilPromise(std::string task_type, int32_t seq_num, std::string pl) {
        auto it = promises_.find(task_type);
        if (it == promises_.end()) {
            std::cout << "ERROR, fulfilPromise() not working for " << task_type << std::endl;
            return;
        }
        auto &mp = it->second;
        {
            std::lock_guard<std::mutex> lck(*pmtx_[task_type]);
            mp[seq_num].set_value(pl);
            mp.erase(seq_num);
        }
    }
    
private:
    bool is_sq_ = false;
    std::unordered_map<std::string, std::atomic<int32_t>> seqnums_;
    std::unordered_map<std::string, std::unordered_map<int32_t, std::promise<std::string>>> promises_;
    std::unordered_map<std::string, std::shared_ptr<std::mutex>> pmtx_;
    std::unordered_map<std::string, std::shared_ptr<TaskHandler>> handlers_;
};