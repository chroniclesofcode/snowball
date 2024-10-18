#include "MainFunction.hpp"
#include "user.pb.h"

void ProjectImpl::mainFunction() {
    std::cout << "main function executed" << std::endl;
    // compute::ExampleTask example;
    
    // example.set_num1(1092389);
    // example.set_num2(69);
    // std::future<std::string> ft = distributeTask("test", example); // DISTRIBUTE TASK TO VOLUNTEERS
    
    // compute::StringList strlist;
    // DeserializeTask(ft.get(), strlist); // MUST USE TO DESERIALIZE FUTURES
    // std::cout << "Hooray! Outputting string list: ";
    // for (int i = 0; i < strlist.stuff_size(); i++) {
    //     std::cout << "\"" << strlist.stuff(i) << "\" ";
    // }
    // std::cout << std::endl;


    user::ExampleTask example;
    std::vector<std::future<std::string>> futs;
    int max_primes = 100000;
    int increment = 100;
    for (int i = 0; i < max_primes; i += increment) {
        example.set_num1(i);
        example.set_num2(i + increment);
        futs.push_back(distributeTask("test", example));
    }

    for (auto& f : futs) {
        user::VectorList prime_list;
        DeserializeTask(f.get(), prime_list);
        for (int i = 0; i < prime_list.stuff_size(); i++) {
            std::cout << prime_list.stuff(i) << " ";
        }
    }
    std::cout << "\n\ndone!\n\n" << std::endl;
}