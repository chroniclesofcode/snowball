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

    void processQueues();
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
    std::future<std::string> distributeTask(std::string task_type, google::protobuf::Message &msg);

    template<typename T>
    bool DeserializeTask(std::string s, T &obj) {
        static_assert(std::is_base_of<google::protobuf::Message, T>::value, 
                    "T must be a subclass of google::protobuf::Message");
        if (!obj.ParseFromString(s)) return false;
        else return true;
    }

private:
    Server* _server;
    TaskRegistry _registry = TaskRegistry(true);

    // Map of volunteers
    std::mutex _mtx_vol;
    std::deque<ClientID> _inactive_volunteers;
    std::unordered_set<ClientID> _active_volunteers;

    std::unordered_map<ClientID, VolunteerRecord> _volunteers;
    std::unordered_map<SequenceID, TaskRecord> _active_tasks;


    // Queue for distributing tasks
    // Manager will take from this queue constantly and distribute it
    // idea is the main function will run on a seperate thread, when it encounters a distribute function
    // it will put it into the queue and make a future for it. it will then continue on as usual until it needs
    // the future. the manager on a seperate thread will wait for something to come into the queue, when it comes into
    // queue it will take from the queue and run distribute task on it, and add it to active tasks. distribute tasks
    // will find a person who is least active and send it to them to process.
    const int END_QUEUE = 0;
    std::mutex _mtx_qOut;
    chroniqueue::spsc_queue<compute::TaskRequest> _qIn = chroniqueue::spsc_queue<compute::TaskRequest>(12);
    chroniqueue::spsc_queue<compute::TaskRequest> _qOut = chroniqueue::spsc_queue<compute::TaskRequest>(12);
};