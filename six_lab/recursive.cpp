// recursive mutex
#include <iostream>
#include <thread>
#include <mutex>

class FibonacciCalculator {
private:
    mutable std::recursive_mutex fib_mutex;
    mutable int calculation_count;

public:
    FibonacciCalculator() : calculation_count(0) {}

    int fibonacci(int n) const {
        std::lock_guard<std::recursive_mutex> lock(fib_mutex);
        calculation_count++;

        if (n <= 1) {
            return n;
        }

        return fibonacci(n - 1) + fibonacci(n - 2);
    }

    int get_calculation_count() const {
        std::lock_guard<std::recursive_mutex> lock(fib_mutex);
        return calculation_count;
    }
};

void calculate_fibonacci(FibonacciCalculator& calc, int n, int id) {
    std::cout << "Thread " << id << " calculating Fibonacci(" << n << ")..." << std::endl;
    int result = calc.fibonacci(n);
    std::cout << "Fibonacci(" << n << ") = " << result << " (thread " << id << ")" << std::endl;
}

int main() {
    FibonacciCalculator calc;

    std::thread t1(calculate_fibonacci, std::ref(calc), 15, 1);
    std::thread t2(calculate_fibonacci, std::ref(calc), 10, 2);

    t1.join();
    t2.join();

    std::cout << "\nTotal calculations: " << calc.get_calculation_count() << std::endl;

    return 0;
}