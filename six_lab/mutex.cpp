#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

class Counter {
private:
    int value;
    std::mutex counter_mutex;

public:
    Counter() : value(0) {}

    void increment(int amount) {
        std::lock_guard<std::mutex> lock(counter_mutex);
        value += amount;
    }

    int get_value() const {
        std::lock_guard<std::mutex> lock(counter_mutex);
        return value;
    }
};

void worker(Counter& counter, int id, int increments) {
    std::cout << "Worker " << id << " started" << std::endl;
    for (int i = 0; i < increments; ++i) {
        counter.increment(1);
        if (i % (increments / 4) == 0) {
            std::cout << "Worker " << id << " completed " << i << "/" << increments << std::endl;
        }
    }
    std::cout << "Worker " << id << " finished" << std::endl;
}

int main() {
    Counter counter;
    const int num_workers = 10;
    const int increments_per_worker = 1000;

    std::vector<std::thread> workers;
    for (int i = 0; i < num_workers; ++i) {
        workers.emplace_back(worker, std::ref(counter), i + 1, increments_per_worker);
    }

    for (auto& w : workers) {
        w.join();
    }

    std::cout << "\nExpected counter value: " << num_workers * increments_per_worker << std::endl;
    std::cout << "Actual counter value: " << counter.get_value() << std::endl;

    return 0;
}