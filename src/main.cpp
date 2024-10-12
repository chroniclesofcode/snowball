#include "snowball/Shared.hpp"
#include "snowball/Init.hpp"
namespace asio = boost::asio;

int main(int argc, char **argv) {
    std::cout << "\n======= Welcome to Snowball =======\n\n";
    std::cout << "Type 1 to create a project, 2 to volunteer compute to a project.\n\n";
    uint32_t opscode;
    std::cin >> opscode;
    if (opscode == 1) {
        InitServer();
    } else if (opscode == 2) {
        InitClient();
    } 
    return 0;
}