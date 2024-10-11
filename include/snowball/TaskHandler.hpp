#pragma once
#include <string>
#include "compute.pb.h"

class TaskHandler {
public:
    virtual ~TaskHandler() {}

    std::string SerializeTask(google::protobuf::Message& msg) {
        std::string ret;
        if (!msg.SerializeToString(&ret)) {
            std::cout << "ERROR SERIALIZING\n";
            return "";
        }
        return ret;
    }

    template<typename T>
    bool DeserializeTask(std::string s, T &obj) {
        static_assert(std::is_base_of<google::protobuf::Message, T>::value, 
                  "T must be a subclass of google::protobuf::Message");
        if (!obj.ParseFromString(s)) return false;
        else return true;
    }

    void handleTask() {}
    virtual std::string execute(std::string &msg) = 0;
};