#include "snowball/Shared.hpp"
#include "snowball/Project.hpp"
#include "snowball/Client.hpp"

// #define SERVER "192.168.86.81" // If you are host, put local IP
#define PORTNUM 60000

// Init server by creating project object
void InitServer() {
    Project project(PORTNUM);
    project.start();
}

// Init client by continually receiving messages to send to server
void InitClient() {
    std::cout << "Please enter a username: " << std::endl;
    std::string username;
    std::cin >> username;
    std::string SERVER = "127.0.0.1";
    std::cout << "Please enter a server IP: " << std::endl;
    //std::cin >> SERVER;
    Client c;
    bool is_connected = c.connect(SERVER, PORTNUM);
    if (!is_connected) {
        std::cout << "Failed to connect... Ending program." << std::endl;
        exit(1);
    }
    c.start(username);
}