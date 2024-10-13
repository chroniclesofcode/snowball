#pragma once
#include <vector>
#include <list>
#include <string>
#include <random>
#include <unordered_map>
#include <algorithm>
#include "snowball/TaskRegistry.hpp"
#include "snowball/Utilities.hpp"
#include "Volunteer.hpp"

class Server;

class Manager {
public:
    Manager(Server* s);
    ~Manager();

    ReturnCode addClient(ClientID id, std::string name);
    ReturnCode startProject();
    ReturnCode endProject();
    void distributeTask();

    void mainFunction();

private:
    Server* _server;

    // Map of volunteers
    
    std::unordered_set<ClientID> active_volunteers;
    std::unordered_set<ClientID> inactive_volunteers;
    std::unordered_map<ClientID, Volunteer> volunteers;
    std::unordered_map<SequenceID, Task> active_tasks;


    // Queue for distributing tasks
    // Manager will take from this queue constantly and distribute it
    // idea is the main function will run on a seperate thread, when it encounters a distribute function
    // it will put it into the queue and make a future for it. it will then continue on as usual until it needs
    // the future. the manager on a seperate thread will wait for something to come into the queue, when it comes into
    // queue it will take from the queue and run distribute task on it, and add it to active tasks. distribute tasks
    // will find a person who is least active and send it to them to process.
};