#include "snowball/TaskRegistry.hpp"

// Include your handler files here
#include "Task1.hpp"

// User must register all their Handlers/Tasks here with a string keyword.
// This Task will execute (with input and return output as defined by the user)
// when the task with the associated string is sent.
// void registerTask(std::string, std::make_shared<Taskname>());
void TaskRegistry::init() {
    registerTask("test", std::make_shared<Task1>());
}