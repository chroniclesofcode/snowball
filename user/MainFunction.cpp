#include "snowball/Manager.hpp"

void Manager::mainFunction() {
    std::cout << "main function executed" << std::endl;
    compute::ExampleTask example;
    example.set_num1(34);
    example.set_num2(69);

    distributeTask("test", example);
}