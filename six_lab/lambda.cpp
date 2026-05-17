// lambda

#include <iostream>
#include <thread>
#include <vector>
#include <numeric>

int main() {
    std::vector<int> data = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    double average = 0.0;

    auto calculate_average = [&average, &data]() {
        double sum = std::accumulate(data.begin(), data.end(), 0.0);
        average = sum / data.size();

        std::this_thread::sleep_for(std::chrono::seconds(1));
        };

    std::thread t(calculate_average);
    std::cout << "Calculating average in background..." << std::endl;

    std::cout << "Main thread is free to do other work" << std::endl;

    t.join();
    std::cout << "Average value: " << average << std::endl;

    return 0;
}