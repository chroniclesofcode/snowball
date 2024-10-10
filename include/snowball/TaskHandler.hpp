#pragma once

class TaskHandler {
public:
    virtual ~TaskHandler() {}
    void handleTask() {}
    virtual void execute() = 0;
};