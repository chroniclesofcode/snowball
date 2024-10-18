#include <iostream>
#include <vector>
#include <thread>
#include <algorithm>
#include "snowball/Manager.hpp"
#include "snowball/Utilities.hpp"
#include "snowball/Server.hpp"
#include "snowball/Logger.hpp"
#include "snowball/LoopSleeper.hpp"

Manager::Manager(Server *s) : server_{s} {}

Manager::~Manager() = default;

ReturnCode Manager::_addClient(ClientID id, std::string name) {
    // add to dequeue and map of volunteers
    inactive_volunteers_.push_back(id);
    volunteers_.emplace(id, VolunteerRecord(name));
    return ReturnCode(0);
}

ReturnCode Manager::_removeClient(ClientID id, std::string name) {
    // remove from inactive_volunteers_ deque
    auto it = std::find(inactive_volunteers_.begin(), inactive_volunteers_.end(), id);
    if (it != inactive_volunteers_.end()) {
        inactive_volunteers_.erase(it);
    }

    // remove from volunteers_ map
    auto volunteerIt = volunteers_.find(id);
    if (volunteerIt != volunteers_.end()) {
        volunteers_.erase(volunteerIt);
    }

    // remove from active_volunteers_ set if present
    if (active_volunteers_.find(id) != active_volunteers_.end()) {
        active_volunteers_.erase(id);
        // MUST RESEND IF IT IS IN HERE
    }

    return ReturnCode(0); // Return success
}

void Manager::_pushTaskOut(compute::TaskRequest tr) {
    // Ensure SPSC -> single producer. There is a chance the main function will
    // spawn threads which call distributetask, which will call multiple
    // instances of _pushTaskOut. We don't want to push in at the same time
    std::lock_guard<std::mutex> lck(mtx_qOut_);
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
    LoopSleeper ls;
    bool is_end = false;
    bool work_done = true;
    while (!is_end) {
        ls.check_and_sleep(work_done);
        work_done = false;
        while (!_qIn.empty()) {
            work_done = true;
            compute::TaskRequest tr;
            if (_qIn.pop(tr)) {
                if (tr.sequence_num() == END_QUEUE) {
                    // sentinel value reached, end thread
                    is_end = true;
                    break;
                }
                registry_.fulfilPromise(std::move(tr.task_type()), tr.sequence_num(), std::move(tr.payload()));
                setInactiveVolunteer(tr.runner());
            }
        }
    }
}

void Manager::processOutQ() {
    LoopSleeper ls;
    bool is_end = false;
    bool work_done = true;
    while (!is_end) {
        ls.check_and_sleep(work_done);
        work_done = false;
        while (!inactive_volunteers_.empty() && !_qOut.empty()) {
            work_done = true;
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
                server_->sendTask(volunteer_id, tr);
            }
        }
    }
}

ClientID Manager::getInactiveVolunteer() {
    std::lock_guard<std::mutex> lck(mtx_vol_);
    auto volunteer_id = inactive_volunteers_.front();
    inactive_volunteers_.pop_front();
    active_volunteers_.insert(volunteer_id);
    return volunteer_id;
}

void Manager::setInactiveVolunteer(ClientID cid) {
    std::lock_guard<std::mutex> lck(mtx_vol_);
    active_volunteers_.erase(cid);
    inactive_volunteers_.push_back(cid);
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
    if (processOut.joinable())
        processOut.join();
    
    server_->sendEndProjectMsg();
    return ReturnCode(0);
}

ReturnCode Manager::_endProject() {
    LOGGER("Ending project");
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
    return registry_.getSeqNumIncrement(task_type);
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
    return registry_.getFuture(std::move(task_type), seq_num);
}