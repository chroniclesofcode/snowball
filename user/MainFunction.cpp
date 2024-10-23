#include "MainFunction.hpp"
#include "user.pb.h"
#include <chrono>

// This is where you implement your main logic and distribute tasks, retrieve them,
// and combine them. This is also where you write all your calculations to a file
// in your location of choice. Please make sure you retrieve all futures you send out
// so that you don't cause a memory leak. For a more detailed example, please refer to 
// the files under "/projects/default_primes".
void ProjectImpl::mainFunction() {
    user::ExampleTask example;
    std::vector<std::future<std::string>> futs;
    for (int i = 0; i < 5; i ++) {
        // distributeTask will return a future.
        // Takes "string", which is a task you have registered in TaskRegistry.cpp
        // and a protobuf message, which is your input to the "test" function
        std::cout << "Distributing test " << i << std::endl;
        futs.push_back(distributeTask("test", example));
    }

    for (auto& f : futs) {
        // the future will return a string, which you will deserialize into your
        // return value using our provided function DeserializeTask.
        user::VectorList example_ret;
        DeserializeTask(f.get(), example_ret);
    }
}