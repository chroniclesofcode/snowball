#pragma once

// #define DEBUG 1

#ifdef DEBUG
    #define LOGGER(msg) (std::cout << "DEBUG: " << __FILE__ << ":" << __LINE__ << ": " << msg << std::endl)
#else
    #define LOGGER(msg) do {} while(0)
#endif