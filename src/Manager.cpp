#include <iostream>
#include <vector>
#include <thread>
#include <algorithm>
#include "snowball/Manager.hpp"
#include "snowball/Utilities.hpp"
#include "snowball/Server.hpp"
#include "snowball/Logger.hpp"

Manager::Manager(Server *s) : _server{s} {}

Manager::~Manager() = default;

ReturnCode Manager::_addClient(ClientID id, std::string name) {
    // add to dequeue and map of volunteers
    _inactive_volunteers.push_back(id);
    _volunteers.emplace(id, VolunteerRecord(name));
    return ReturnCode(0);
}

ReturnCode Manager::_removeClient(ClientID id, std::string name) {
    // remove from _inactive_volunteers deque
    auto it = std::find(_inactive_volunteers.begin(), _inactive_volunteers.end(), id);
    if (it != _inactive_volunteers.end()) {
        _inactive_volunteers.erase(it);
    }

    // remove from _volunteers map
    auto volunteerIt = _volunteers.find(id);
    if (volunteerIt != _volunteers.end()) {
        _volunteers.erase(volunteerIt);
    }

    // remove from _active_volunteers set if present
    if (_active_volunteers.find(id) != _active_volunteers.end()) {
        _active_volunteers.erase(id);
        // MUST RESEND IF IT IS IN HERE
    }

    return ReturnCode(0); // Return success
}

void Manager::_pushTaskOut(compute::TaskRequest tr) {
    // Ensure SPSC -> single producer. There is a chance the main function will
    // spawn threads which call distributetask, which will call multiple
    // instances of _pushTaskOut. We don't want to push in at the same time
    std::lock_guard<std::mutex> lck(_mtx_qOut);
    while(!_qOut.push(tr));
}

void Manager::_pushTaskIn(compute::TaskRequest tr) {
    while(!_qIn.push(tr));
}

/*
need to process qIn and qOut on separate threads. For now, both will sleep on
a condition variable. Later, it will sleep on an atomic.
*/

void Manager::processInQ() {
    bool is_end = false;
    while (!is_end) {
        while (!_qIn.empty()) {
            
            compute::TaskRequest tr;
            if (_qIn.pop(tr)) {
                if (tr.sequence_num() == END_QUEUE) {
                    // sentinel value reached, end thread
                    
                    is_end = true;
                    break;
                }
                _registry.fulfilPromise(std::move(tr.task_type()), tr.sequence_num(), std::move(tr.payload()));
                setInactiveVolunteer(tr.runner());
            }
        }
    }std::cout << "waiting!" << std::endl;
}

void Manager::processOutQ() {
    bool is_end = false;
    while (!is_end) {
        while (!_inactive_volunteers.empty() && !_qOut.empty()) {
            compute::TaskRequest tr;
            if (_qOut.pop(tr)) {
                if (tr.sequence_num() == END_QUEUE) {
                    // sentinel value reached, end thread
                    is_end = true;
                    break;
                }
                // Here, do calculations to find an inactive user to send
                // the task to. Currently, placeholder is a random person
                // called "person".

                auto volunteer_id = getInactiveVolunteer();
                tr.set_runner(volunteer_id);
                _server->sendTask(volunteer_id, tr);
            }
        }
    }
    std::cout << "waiting!!!!!!" << std::endl;
}

void Manager::processQueues() {
    bool is_end = false;
    while (!is_end) {
        if (_qIn.empty() && _qOut.empty()) {
            std::this_thread::yield();
        }
        while (!_qIn.empty()) {
            compute::TaskRequest tr;
            if (_qIn.pop(tr)) {
                _registry.fulfilPromise(std::move(tr.task_type()), tr.sequence_num(), std::move(tr.payload()));
            }
        }
        while (!_inactive_volunteers.empty() && !_qOut.empty()) {
            compute::TaskRequest tr;
            if (_qOut.pop(tr)) {
                if (tr.sequence_num() == END_QUEUE) {
                    // sentinel value reached, end thread
                    is_end = true;
                    break;
                }
                // Here, do calculations to find an inactive user to send
                // the task to. Currently, placeholder is a random person
                // called "person".

                auto volunteer_id = getInactiveVolunteer();
                tr.set_runner(volunteer_id);

                _server->sendTask(volunteer_id, tr);
            }
        }
    }
}

ClientID Manager::getInactiveVolunteer() {
    std::lock_guard<std::mutex> lck(_mtx_vol);
    auto volunteer_id = _inactive_volunteers.front();
    _inactive_volunteers.pop_front();
    _active_volunteers.insert(volunteer_id);
    return volunteer_id;
}

void Manager::setInactiveVolunteer(ClientID cid) {
    std::lock_guard<std::mutex> lck(_mtx_vol);
    _active_volunteers.erase(cid);
    _inactive_volunteers.push_back(cid);
}

ReturnCode Manager::_startProject() {
    std::thread processIn(&Manager::processInQ, this);
    std::thread processOut(&Manager::processOutQ, this);

    mainFunction();

    // Sentinel variable to end the thread for processLoop
    // when processLoop extracts END_QUEUE, it will break
    compute::TaskRequest senti;
    senti.set_sequence_num(END_QUEUE);
    _pushTaskIn(senti);
    _pushTaskOut(senti);

    if (processIn.joinable())
        processIn.join();
    if(processOut.joinable())
        processOut.join();

    std::cout << "reached";
    return ReturnCode(0);
}

ReturnCode Manager::_endProject() {
    std::cout << "holy smokes... project ended :(" << std::endl;
    return ReturnCode(0);
}

void Manager::createAndSendTask(std::string task_type, int32_t seq_num, std::string pl) {
    compute::TaskRequest tr;
    tr.set_task_type(task_type);
    tr.set_sequence_num(seq_num);
    tr.set_payload(pl);
    _pushTaskOut(tr);
}

int32_t Manager::allocateSeqNum(const std::string& task_type) {
    // We need a pool of tasks (perhaps from the registry? in map form.)
    return _registry.getSeqNumIncrement(task_type);
}

std::future<std::string> Manager::distributeTask(std::string task_type, google::protobuf::Message &msg) {
    std::string pl;
    if (!msg.SerializeToString(&pl)) {
        std::cout << "ERROR SERIALIZING\n";
        return std::future<std::string>();
    }
    int32_t seq_num = allocateSeqNum(task_type);
    if (seq_num == 0) {
        std::cout << "ERROR: " << task_type << " not registered. Cannot distribute task." << std::endl;
        return std::future<std::string>();
    }
    createAndSendTask(task_type, seq_num, std::move(pl));
    return _registry.getFuture(std::move(task_type), seq_num);
}