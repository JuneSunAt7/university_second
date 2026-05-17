#include <iostream>
#include <thread>
#include <vector>

void data_processor(int id) {
    std::cout << "Processor " << id << " started" << std::endl;
    for (int i = 0; i < 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "Processor " << id << " step " << i + 1 << "/5" << std::endl;
    }
    std::cout << "Processor " << id << " completed" << std::endl;
}

int main() {
    std::cout << "Creating data processing system..." << std::endl;

    {
        std::vector<std::jthread> processors;
        for (int i = 0; i < 3; ++i) {
            processors.emplace_back(data_processor, i + 1);
        }

        std::cout << "All processors launched, main thread continues..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));

       
    } 

    std::cout << "All processors have completed their work" << std::endl;
    return 0;
}