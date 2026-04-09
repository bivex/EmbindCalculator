// calculator.cpp
#include <emscripten/bind.h>
#include <string>
#include <cmath>
#include <vector>

class Calculator {
private:
    double memory = 0.0;
    std::vector<double> history;

public:
    Calculator() = default;

    // Базовые операции
    int add(int a, int b) const {
        return a + b;
    }

    int subtract(int a, int b) const {
        return a - b;
    }

    int multiply(int a, int b) const {
        return a * b;
    }

    double divide(double a, double b) const {
        if (b == 0.0) return NAN;
        return a / b;
    }

    // Степень и корень
    double power(double base, double exp) const {
        return std::pow(base, exp);
    }

    double squareRoot(double x) const {
        if (x < 0) return NAN;
        return std::sqrt(x);
    }

    // Тригонометрия
    double sin(double x) const {
        return std::sin(x);
    }

    double cos(double x) const {
        return std::cos(x);
    }

    double tan(double x) const {
        return std::tan(x);
    }

    // Факториал (для небольших чисел)
    int factorial(int n) const {
        if (n < 0) return -1;
        if (n == 0 || n == 1) return 1;
        int result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }

    // Фибоначчи
    int fibonacci(int n) const {
        if (n <= 0) return 0;
        if (n == 1) return 1;
        int a = 0, b = 1;
        for (int i = 2; i <= n; ++i) {
            int temp = a + b;
            a = b;
            b = temp;
        }
        return b;
    }

    // Работа с памятью
    void memoryStore(double value) {
        memory = value;
    }

    double memoryRecall() const {
        return memory;
    }

    void memoryClear() {
        memory = 0.0;
    }

    double memoryAdd(double value) {
        memory += value;
        return memory;
    }

    // История вычислений
    void addToHistory(double value) {
        history.push_back(value);
    }

    std::string getHistory() const {
        if (history.empty()) return "История пуста";
        std::string result = "История:\n";
        for (size_t i = 0; i < history.size() && i < 10; ++i) {
            result += std::to_string(i + 1) + ": " + std::to_string(history[i]) + "\n";
        }
        return result;
    }

    void clearHistory() {
        history.clear();
    }

    // Готовое сообщение
    std::string greet(const std::string& name) const {
        return "Привет, " + name + "! Это C++ внутри WebAssembly 🔥";
    }

    // Информация о калькуляторе
    std::string getInfo() const {
        return "C++ Calculator v2.0\nФункций: 15+\nПамять: " + std::to_string(memory);
    }
};

// Экспортируем класс в JavaScript через Embind
EMSCRIPTEN_BINDINGS(calculator_module) {
    emscripten::class_<Calculator>("Calculator")
        .constructor<>()
        // Базовые операции
        .function("add", &Calculator::add)
        .function("subtract", &Calculator::subtract)
        .function("multiply", &Calculator::multiply)
        .function("divide", &Calculator::divide)
        // Степень и корень
        .function("power", &Calculator::power)
        .function("squareRoot", &Calculator::squareRoot)
        // Тригонометрия
        .function("sin", &Calculator::sin)
        .function("cos", &Calculator::cos)
        .function("tan", &Calculator::tan)
        // Специальные функции
        .function("factorial", &Calculator::factorial)
        .function("fibonacci", &Calculator::fibonacci)
        // Память
        .function("memoryStore", &Calculator::memoryStore)
        .function("memoryRecall", &Calculator::memoryRecall)
        .function("memoryClear", &Calculator::memoryClear)
        .function("memoryAdd", &Calculator::memoryAdd)
        // История
        .function("addToHistory", &Calculator::addToHistory)
        .function("getHistory", &Calculator::getHistory)
        .function("clearHistory", &Calculator::clearHistory)
        // Разное
        .function("greet", &Calculator::greet)
        .function("getInfo", &Calculator::getInfo);
}
