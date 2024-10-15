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

ReturnCode Manager::addClient(ClientID id, std::string name) {
    // add to dequeue and map of volunteers
    _inactive_volunteers.push_back(id);
    _volunteers.emplace(id, VolunteerRecord(name));
    return ReturnCode(0);
}

ReturnCode Manager::removeClient(ClientID id, std::string name) {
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

void Manager::pushTaskOut(compute::TaskRequest tr) {
    while(!_qOut.push(tr));
}

void Manager::pushTaskIn(compute::TaskRequest tr) {
    while(!_qIn.push(tr));
}

void Manager::processQueues() {
    bool is_end = false;
    while (!is_end) {
        if (_qIn.empty() && _qOut.empty()) {
            std::this_thread::yield();
        }
        /*
        while (!_qIn.empty()) {
            compute::TaskRequest tr;
            if (_qIn.pop(tr)) {

            }
        }
        */
        while (!_inactive_volunteers.empty() && !_qOut.empty()) {
            compute::TaskRequest tr;
            if (_qOut.pop(tr)) {
                if (tr.sequence_num() == END_QUEUE) {
                    is_end = true;
                    break;
                }
                // Here, do calculations to find an inactive user to send
                // the task to. Currently, placeholder is a random person
                // called "person".

                auto volunteer_id = _inactive_volunteers.front();
                _inactive_volunteers.pop_front();
                //auto volunteer_name = _volunteers[volunteer_id].uname;

                _server->sendTask(volunteer_id, tr);
            }
        }
    }
}

ReturnCode Manager::startProject() {
    std::thread processLoop(&Manager::processQueues, this);

    mainFunction();

    /*
    // Sentinel variable to end the thread for processLoop
    // when processLoop extracts END_QUEUE, it will break
    compute::TaskRequest senti;
    senti.set_sequence_num(END_QUEUE);
    while (!_qOut.push(senti));
    */

    if (processLoop.joinable()) 
        processLoop.join();
    return ReturnCode(0);
}

ReturnCode Manager::endProject() {
    std::cout << "holy smokes... project ended :(" << std::endl;
    return ReturnCode(0);
}

// This function needs a rework to return a future!
// But it should also assign it a proper sequence number
void Manager::distributeTask(std::string task_type, google::protobuf::Message &msg) {
    std::string pl;
    if (!msg.SerializeToString(&pl)) {
        std::cout << "ERROR SERIALIZING\n";
        return;
    }
    int32_t seq_num = allocateSeqNum(task_type);
    if (seq_num == 0) {
        std::cout << "ERROR: " << task_type << " not registered. Cannot distribute task." << std::endl;
        return;
    }
    createAndSendTask(std::move(task_type), seq_num, std::move(pl));
}

void Manager::createAndSendTask(std::string task_type, int32_t seq_num, std::string pl) {
    compute::TaskRequest tr;
    tr.set_task_type(task_type);
    tr.set_sequence_num(seq_num);
    tr.set_payload(pl);
    pushTaskOut(tr);
}

int32_t Manager::allocateSeqNum(const std::string& task_type) {
    // We need a pool of tasks (perhaps from the registry? in map form.)
    return _registry.getSeqNumIncrement(task_type);
}