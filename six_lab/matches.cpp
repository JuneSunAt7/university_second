#include <iostream>
#include <thread>
#include <vector>
#include <cmath>
#include <chrono>

struct PhysicsSimulator {
    std::vector<double> positions;
    std::vector<double> velocities;

    PhysicsSimulator(int particle_count) :
        positions(particle_count, 0.0),
        velocities(particle_count, 0.0)
    {
        for (int i = 0; i < particle_count; ++i) {
            positions[i] = i * 0.1;
            velocities[i] = std::sin(i * 0.1);
        }
    }

    double simulate(int steps, double time_step) {
        auto start = std::chrono::high_resolution_clock::now();

        for (int step = 0; step < steps; ++step) {
    
            for (size_t i = 0; i < positions.size(); ++i) {
                double force = -std::sin(positions[i]);
                velocities[i] += force * time_step;
                positions[i] += velocities[i] * time_step;
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Simulation completed in " << duration.count() << " ms" << std::endl;
        double sum = 0.0;
        for (double pos : positions) sum += pos;
        return sum / positions.size();
    }
};

int main() {
    PhysicsSimulator simulator(1000000); 

    double result = 0.0;
    std::thread sim_thread([&result, &simulator]() {
        result = simulator.simulate(1000, 0.01);
        });

    std::cout << "Physics simulation started in background..." << std::endl;
    std::cout << "Main thread can perform other tasks..." << std::endl;

    for (int i = 0; i < 5; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Main thread working... (" << i + 1 << "/5)" << std::endl;
    }

    sim_thread.join();
    std::cout << "Simulation result (average position): " << result << std::endl;

    return 0;
}