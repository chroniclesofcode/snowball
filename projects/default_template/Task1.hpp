#pragma once
#include <iostream>
#include <string>
#include "snowball/TaskHandlerT.hpp" // Need this include

#include "user.pb.h"

// This is the template file for a specific Task. This will be run on the 
// Volunteer machines. Inherit from TaskHandlerT and provide your specifications
// of input/output. Then, do your processing and return according to the types.
// This will be forwarded to the MainFunction which will receive your data.
class Task1 : public TaskHandlerT<user::ExampleTask, user::VectorList> {
    user::VectorList execute(const user::ExampleTask &task) {

        std::cout << "Ran Task1" << std::endl;

        user::VectorList ret; // User-defined return value for this specific task

        return ret;
    }
};
