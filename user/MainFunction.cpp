#include "MainFunction.hpp"
#include "user.pb.h"
#include <chrono>
#include <thread>

// This is where you implement your main logic and distribute tasks, retrieve them,
// and combine them. This is also where you write all your calculations to a file
// in your location of choice. Please make sure you retrieve all futures you send out
// so that you don't cause a memory leak. For a more detailed example, please refer to 
// the files under "/projects/default_primes".
void ProjectImpl::mainFunction() {
    user::ExampleTask example;
    //std::vector<std::future<user::VectorList>> futs;

    for (int i = 0; i < 100000000; i ++) {
        // distributeTask will return a future. The future NEEDS to match what
        // your task will be returning
        std::cout << "Distributing test " << i << std::endl;
        //futs.push_back(DistributeTask<user::ExampleTask, user::VectorList>("test", example));
        std::future<user::VectorList> curr_fut = DistributeTask<user::ExampleTask, user::VectorList>("test", example);
        user::VectorList v = curr_fut.get();
        std::cout << "received task!" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    /*
    for (auto& f : futs) {
        // the future will return a string, which you will deserialize into your
        // return value using our provided function DeserializeTask.
        user::VectorList example_ret = f.get();
        std::cout << "Received future!" << std::endl;
    }
    */
}