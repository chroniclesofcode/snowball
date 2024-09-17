#include "snowball/Utilities.hpp"

// Detects whether or not there is input to be read using the select system call.
// It will check pretty much instantaneously - used to get input from user
// without blocking.
int kbhit(void)
{
    // timeout structure passed into select
    struct timeval tv;
    // fd_set passed into select
    fd_set fds;
    // Set up the timeout.  here we can wait for 1 second
    tv.tv_sec = 0;
    tv.tv_usec = 5;

    // Zero out the fd_set - make sure it's pristine
    FD_ZERO(&fds);
    // Set the FD that we want to read
    FD_SET(STDIN_FILENO, &fds); //STDIN_FILENO is 0
    // select takes the last file descriptor value + 1 in the fdset to check,
    // the fdset for reads, writes, and errors.  We are only passing in reads.
    // the last parameter is the timeout.  select will return if an FD is ready or 
    // the timeout has occurred
    select(STDIN_FILENO+1, &fds, NULL, NULL, &tv);
    // return 0 if STDIN is not ready to be read.
    return FD_ISSET(STDIN_FILENO, &fds);
}

bool isNumeric(const std::string &str) {
    for (int i = 0; i < str.size(); i++) {
        char c = str[i];
        if (i == 0 && c == '-') {
            if (str.size() == 1) return false;
            continue;
        }
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}


ReturnCode::ReturnCode(uint8_t c, std::string s, std::string bs) : code{c}, message{s}, broadcast_message{bs} { }