// semaphore

#include <iostream>
#include <thread>
#include <vector>
#include <semaphore>
#include <chrono>
#include <random>

class APIRequestManager {
private:
    std::counting_semaphore<3> api_semaphore; 
    mutable std::mutex display_mutex;

public:
    APIRequestManager() : api_semaphore(3) {}

    void make_request(int client_id, const std::string& endpoint) {
        {
            std::lock_guard<std::mutex> lock(display_mutex);
            std::cout << "Client " << client_id << " requesting access to " << endpoint << "..." << std::endl;
        }

        api_semaphore.acquire();

        {
            std::lock_guard<std::mutex> lock(display_mutex);
            std::cout << "Client " << client_id << " got access to " << endpoint << std::endl;
        }
    // imitation of API
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(300, 1000);

        std::this_thread::sleep_for(std::chrono::milliseconds(distrib(gen)));

        {
            std::lock_guard<std::mutex> lock(display_mutex);
            std::cout << "Client " << client_id << " completed request to " << endpoint << std::endl;
        }

        api_semaphore.release();
    }
};

void client_task(APIRequestManager& manager, int client_id) {
    std::vector<std::string> endpoints = {
        "/users", "/products", "/orders", "/payments", "/analytics"
    };

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, endpoints.size() - 1);

    for (int i = 0; i < 4; ++i) {
        int endpoint_index = distrib(gen);
        manager.make_request(client_id, endpoints[endpoint_index]);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

int main() {
    APIRequestManager manager;

    std::cout << "Starting API client simulation with rate limiting (max 3 concurrent requests)..." << std::endl;

    std::vector<std::thread> clients;
    for (int i = 0; i < 8; ++i) {
        clients.emplace_back(client_task, std::ref(manager), i + 1);
    }

    for (auto& t : clients) {
        t.join();
    }

    std::cout << "\nAll API requests completed." << std::endl;
    return 0;
}