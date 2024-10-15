#include "MainFunction.hpp"

void ProjectImpl::mainFunction() {
    std::cout << "main function executed" << std::endl;
    compute::ExampleTask example;
    example.set_num1(1092389);
    example.set_num2(69);
    std::future<std::string> ft = distributeTask("test", example); // DISTRIBUTE TASK TO VOLUNTEERS
    
    compute::StringList strlist;
    DeserializeTask(ft.get(), strlist); // MUST USE TO DESERIALIZE FUTURES
    std::cout << "Hooray! Outputting string list: ";
    for (int i = 0; i < strlist.stuff_size(); i++) {
        std::cout << "\"" << strlist.stuff(i) << "\" ";
    }
    std::cout << std::endl;
}