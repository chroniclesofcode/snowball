#include "MainFunction.hpp"
#include "user.pb.h"
#include <chrono>


void ProjectImpl::mainFunction() {
    auto start = std::chrono::high_resolution_clock::now();

    user::ExampleTask example;
    std::vector<std::future<std::string>> futs;
    int max_primes = 50000000;
    int increment = 100000;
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


    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds" << std::endl;


    std::cout << "\n\ndone!\n\n" << std::endl;
}