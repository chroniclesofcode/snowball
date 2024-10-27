#pragma once
#include <vector>
#include <string>
#include <random>
#include <future>
#include <mutex>
#include <unordered_set>
#include <unordered_map>
#include "snowball/TaskRegistry.hpp"
#include "snowball/Utilities.hpp"
#include "chroniqueue/spsc_queue.hpp"
#include "Volunteer.hpp"

class Server;

class Manager {
public:
    Manager(Server* s);
    virtual ~Manager();

    ReturnCode _addClient(ClientID id, std::string name);
    ReturnCode _removeClient(ClientID id, std::string name);

    ReturnCode _startProject();
    ReturnCode _endProject();

    void _pushTaskOut(compute::TaskRequest tr);
    void _pushTaskIn(compute::TaskRequest tr);

private:

    void processInQ();
    void processOutQ();
    void createAndSendTask(std::string task_type, int32_t seq_num, std::string pl); 
    int32_t allocateSeqNum(const std::string& task_type);
    ClientID getInactiveVolunteer();
    void setInactiveVolunteer(ClientID cid);

// FUNCTIONS FOR THE PROJECT MANAGER
protected:
    // NEEDS TO IMPLEMENT
    virtual void mainFunction() = 0;
public:
    // FUNCTIONS TO FREELY USE
    template<typename RequestT, typename ResponseT>
    std::future<ResponseT> DistributeTask(std::string task_type, const RequestT &msg) {
        std::string pl;
        if (!msg.SerializeToString(&pl)) {
            throw std::runtime_error("Error serializing " + task_type);
        }
        int32_t seq_num = allocateSeqNum(task_type);
        if (seq_num == 0) {
            throw std::runtime_error("ERROR: " + task_type + " not registered. Cannot distribute task.");
        }
        // registry_.getFuture creates and stores a promise, returns the future associated
        std::future<std::string> fut_str = registry_.getFuture(task_type, seq_num);
        createAndSendTask(task_type, seq_num, std::move(pl));
        
        // Returns a future that processes a future lol
        return std::async(std::launch::async | std::launch::deferred, [fut = std::move(fut_str)]() mutable -> ResponseT {
            std::string serialized_resp = fut.get();
            ResponseT response;
            if (!response.ParseFromString(serialized_resp)) {
                throw std::runtime_error("Failed to parse response message.");
            }
            return response;
        });
    }

    template<typename T>
    bool DeserializeTask(std::string s, T &obj) {
        static_assert(std::is_base_of<google::protobuf::Message, T>::value, 
                    "T must be a subclass of google::protobuf::Message");
        if (!obj.ParseFromString(s)) return false;
        else return true;
    }

private:
    Server* server_;
    TaskRegistry registry_ = TaskRegistry(true);

    // Map of volunteers
    std::mutex mtx_vol_;
    std::deque<ClientID> inactive_volunteers_;
    std::unordered_set<ClientID> active_volunteers_;

    std::unordered_map<ClientID, VolunteerRecord> volunteers_;
    std::unordered_map<SequenceID, TaskRecord> active_tasks_;


    // Queue for distributing tasks
    // Manager will take from this queue constantly and distribute it
    // idea is the main function will run on a seperate thread, when it encounters a distribute function
    // it will put it into the queue and make a future for it. it will then continue on as usual until it needs
    // the future. the manager on a seperate thread will wait for something to come into the queue, when it comes into
    // queue it will take from the queue and run distribute task on it, and add it to active tasks. distribute tasks
    // will find a person who is least active and send it to them to process.
    const int END_QUEUE = 0;
    std::mutex mtx_qOut_;
    chroniqueue::spsc_queue<compute::TaskRequest> _qIn = chroniqueue::spsc_queue<compute::TaskRequest>(12);
    chroniqueue::spsc_queue<compute::TaskRequest> _qOut = chroniqueue::spsc_queue<compute::TaskRequest>(12);
};