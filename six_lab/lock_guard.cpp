// lock guard

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <stdexcept>

class TemperatureSensor {
private:
    double current_temp;
    mutable std::mutex sensor_mutex;

public:
    TemperatureSensor(double initial_temp) : current_temp(initial_temp) {}

    void update_temperature(double new_temp) {
        std::lock_guard<std::mutex> lock(sensor_mutex);
        if (new_temp < -50.0 || new_temp > 150.0) {
            throw std::invalid_argument("Temperature out of valid range");
        }
        current_temp = new_temp;
    }

    double get_temperature() const {
        std::lock_guard<std::mutex> lock(sensor_mutex);
        return current_temp;
    }

    void calibrate(double adjustment) {
        std::lock_guard<std::mutex> lock(sensor_mutex);
        current_temp += adjustment;
    }
};

void monitor_sensor(const TemperatureSensor& sensor, int id) {
    try {
        for (int i = 0; i < 10; ++i) {
            double temp = sensor.get_temperature();
            std::cout << "Monitor " << id << " reads temperature: " << temp << "°C" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    catch (const std::exception& e) {
        std::cout << "Monitor " << id << " error: " << e.what() << std::endl;
    }
}

void adjust_sensor(TemperatureSensor& sensor, int id, double adjustment) {
    try {
        std::this_thread::sleep_for(std::chrono::milliseconds(50 * id));
        sensor.calibrate(adjustment);
        std::cout << "Adjuster " << id << " applied adjustment: " << adjustment << "°C" << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Adjuster " << id << " error: " << e.what() << std::endl;
    }
}

int main() {
    TemperatureSensor sensor(25.0);

    std::vector<std::thread> monitors;
    std::vector<std::thread> adjusters;

    for (int i = 0; i < 3; ++i) {
        monitors.emplace_back(monitor_sensor, std::cref(sensor), i + 1);
    }

    adjusters.emplace_back(adjust_sensor, std::ref(sensor), 1, 2.5);
    adjusters.emplace_back(adjust_sensor, std::ref(sensor), 2, -1.8);

    for (auto& m : monitors) m.join();
    for (auto& a : adjusters) a.join();

    std::cout << "\nFinal temperature: " << sensor.get_temperature() << "°C" << std::endl;
    return 0;
}