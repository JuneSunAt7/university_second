// locked 

#include <iostream>
#include <thread>
#include <mutex>

class ResourceA {
private:
    int value;
    mutable std::mutex a_mutex;

public:
    ResourceA(int val) : value(val) {}

    void process(ResourceA& other, int amount) {
        std::scoped_lock lock(a_mutex, other.a_mutex);

        value += amount;
        other.value -= amount;

        std::cout << "Transferred " << amount
            << " from resource " << &other << " to " << this
            << ". New values: " << value << " and " << other.value << std::endl;
    }

    int get_value() const {
        std::lock_guard<std::mutex> lock(a_mutex);
        return value;
    }
};

void worker_task(ResourceA& res1, ResourceA& res2, int id) {
    for (int i = 0; i < 5; ++i) {
        int amount = (id + 1) * 10;
        res1.process(res2, amount);
        std::this_thread::sleep_for(std::chrono::milliseconds(50 * id));
    }
}

int main() {
    ResourceA resource1(1000);
    ResourceA resource2(500);

    std::thread t1(worker_task, std::ref(resource1), std::ref(resource2), 1);
    std::thread t2(worker_task, std::ref(resource2), std::ref(resource1), 2);

    t1.join();
    t2.join();

    std::cout << "\nFinal state:" << std::endl;
    std::cout << "Resource 1: " << resource1.get_value() << std::endl;
    std::cout << "Resource 2: " << resource2.get_value() << std::endl;

    return 0;
}