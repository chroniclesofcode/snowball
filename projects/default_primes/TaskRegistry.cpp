#include "snowball/TaskRegistry.hpp"

// Include your handler files here
#include "ExampleHandler.hpp"

// User must register all their Handlers/Tasks here with a string keyword.
void TaskRegistry::init() {
    registerTask("test", std::make_shared<ExampleHandler>());
}