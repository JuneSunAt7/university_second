#include <iostream>

union IntFloat {
    int i;
    float f;
};

int main() {
    IntFloat data;
    std::cout << "Введите число с плавающей точкой: ";
    std::cin >> data.f;
    std::cout << "Представление этого числа как целого: " << data.i << std::endl;
    return 0;
}