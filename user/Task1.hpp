#pragma once
#include <iostream>
#include <string>
#include "snowball/TaskHandler.hpp" // Need this include

#include "user.pb.h"

// This is the template file for a specific Task. This will be run on the 
// Volunteer machines. Let them take an input via string (protobuf msg), deserialize it,
// perform calculations, repackage it into output (protobuf msg -> string) and return
// it back to the main server.
class Task1 : public TaskHandler {
    std::string execute(std::string &msg) {
        // REQUIRED: at the beginning
        // Need to use DeserializeTask into your object (inherited from TaskHandler)
        user::ExampleTask task;
        DeserializeTask(msg, task); // Converts msg into your chosen task defined in user.proto

        std::cout << "Ran Task1" << std::endl;
        user::VectorList ret; // User-defined return value for this specific task

        // REQUIRED: at the end
        // Need to return SerializeTask (inherited from TaskHandler)
        return SerializeTask(ret);
    }
};
