#include "snowball/Utilities.hpp"
#include "Task.hpp"

class Volunteer {
public:

    Volunteer();

private:

    std::string uname;
    std::map<SequenceID, Task> tasks;

};