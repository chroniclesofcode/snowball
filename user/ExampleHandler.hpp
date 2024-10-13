#pragma once
#include <iostream>
#include <string>
#include "snowball/TaskHandler.hpp"

#include "compute.pb.h"

class ExampleHandler : public TaskHandler {
    std::string execute(std::string &msg) {
        std::cout << "EXECUTED!" << std::endl;
        // REQUIRED: at the beginning
        // Need to use DeserializeTask into your object (inherited from TaskHandler)
        compute::ExampleTask task;
        DeserializeTask(msg, task);

        compute::StringList ret;
        ret.add_stuff("yoyo whats up");
        ret.add_stuff("farewell my friend...");
        ret.add_stuff("no distractions");
        ret.add_stuff("your num1 is: " + std::to_string(task.num1()));
        ret.add_stuff("your num2 is: " + std::to_string(task.num2()));

        // REQUIRED: at the end
        // Need to return SerializeTask (inherited from TaskHandler)
        return SerializeTask(ret);
    }
};
