#include <iostream>
#include <thread>
#include <string>

void process_file(const std::string& filename, int priority, bool verbose) {
    if (verbose) {
        std::cout << "Processing file: " << filename
            << " with priority: " << priority << std::endl;
    }

    for (int i = 0; i <= 100; i += 25) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50 * priority));
        std::cout << "File " << filename << " processed: " << i << "%" << std::endl;
    }
}

int main() {
    std::string file = "report.pdf";
    int priority = 2;

    std::thread t(process_file, file, priority, true);

    std::thread t2([file, priority]() {
        process_file(file, priority, false);
        });

    t.join();
    t2.join();
    return 0;
}