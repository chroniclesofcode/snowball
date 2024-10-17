#pragma once
#include <iostream>
#include <string>
#include "snowball/TaskHandler.hpp"

#include "compute.pb.h"


bool isPrime(int num) {
    if (num < 2) return false;
    for (int i = 2; i <= std::sqrt(num); ++i) {
        if (num % i == 0) return false;
    }
    return true;
}

class ExampleHandler : public TaskHandler {
    std::string execute(std::string &msg) {
        std::cout << "----- executing task! -----" << std::endl;
        // REQUIRED: at the beginning
        // Need to use DeserializeTask into your object (inherited from TaskHandler)
        compute::ExampleTask task;
        DeserializeTask(msg, task);

        compute::VectorList ret;
        int start = task.num1();
        int finish = task.num2();
        std::cout << start << " " << finish << std::endl;
        for (int i = start; i < finish; i++) {
            if (isPrime(i)) ret.add_stuff(i);
        }
        std::cout << "----- task finished! -----" << std::endl;
        // REQUIRED: at the end
        // Need to return SerializeTask (inherited from TaskHandler)
        return SerializeTask(ret);
    }
};
