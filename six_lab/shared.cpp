// shared mutex
#include <iostream>
#include <thread>
#include <shared_mutex>
#include <vector>
#include <random>
#include <chrono>

class WeatherStation {
private:
    double temperature;
    double humidity;
    double pressure;
    mutable std::shared_mutex station_mutex;

public:
    WeatherStation(double temp, double hum, double press)
        : temperature(temp), humidity(hum), pressure(press) {}

    double get_temperature() const {
        std::shared_lock<std::shared_mutex> lock(station_mutex);
        return temperature;
    }

    double get_humidity() const {
        std::shared_lock<std::shared_mutex> lock(station_mutex);
        return humidity;
    }

    double get_pressure() const {
        std::shared_lock<std::shared_mutex> lock(station_mutex);
        return pressure;
    }


    void update_readings(double temp, double hum, double press) {
        std::unique_lock<std::shared_mutex> lock(station_mutex);
        temperature = temp;
        humidity = hum;
        pressure = press;
        std::cout << "Weather updated: "
            << temperature << "°C, "
            << humidity << "%, "
            << pressure << " hPa" << std::endl;
    }

    void get_all_readings(double& temp, double& hum, double& press) const {
        std::shared_lock<std::shared_mutex> lock(station_mutex);
        temp = temperature;
        hum = humidity;
        press = pressure;
    }
};

void display_weather(const WeatherStation& station, int id) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(500, 2000);

    for (int i = 0; i < 5; ++i) {
        double temp = station.get_temperature();
        double hum = station.get_humidity();
        double press = station.get_pressure();

        std::cout << "Display " << id << " readings: "
            << temp << "°C, " << hum << "%, " << press << " hPa" << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(distrib(gen)));
    }
}

void update_weather(WeatherStation& station) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> temp_dist(-10.0, 40.0);
    std::uniform_real_distribution<> hum_dist(20.0, 100.0);
    std::uniform_real_distribution<> press_dist(950.0, 1050.0);

    for (int i = 0; i < 3; ++i) {
        double temp = temp_dist(gen);
        double hum = hum_dist(gen);
        double press = press_dist(gen);

        station.update_readings(temp, hum, press);
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

int main() {
    WeatherStation station(22.5, 65.0, 1013.0);

    std::vector<std::thread> displays;
    for (int i = 0; i < 4; ++i) {
        displays.emplace_back(display_weather, std::cref(station), i + 1);
    }

    std::thread updater(update_weather, std::ref(station));

    for (auto& d : displays) {
        d.join();
    }
    updater.join();

    std::cout << "Weather monitoring completed." << std::endl;
    return 0;
}