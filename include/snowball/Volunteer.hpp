#include "snowball/Utilities.hpp"
#include "Task.hpp"

class VolunteerRecord {
public:

    VolunteerRecord(std::string name) : uname(std::move(name)) {}
    VolunteerRecord() : uname("Unknown") {}
    std::string uname;
private:
};