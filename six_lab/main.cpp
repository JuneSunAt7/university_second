// six lab by uskova

// 6.1

#include <iostream>
#include <thread>

void print_system_info() {
    std::cout << "CPU cores: " << std::thread::hardware_concurrency() << std::endl;
    std::cout << "Current thread ID: " << std::this_thread::get_id() << std::endl;
    std::cout << "System is processing background tasks..." << std::endl;
}

int main() {
    std::thread t(print_system_info);
    std::cout << "Main thread continues execution..." << std::endl;
    t.join();
    return 0;
}