#include "MyPipeLine.h"
#include <iostream>
#include <string>
#include <cctype> 

template<typename T>
void printTrace(const std::vector<T>& trace_values, const std::string& title) {
    std::cout << title << ":\n";
    if (trace_values.empty()) {
        std::cout << "  [пусто]\n";
    } else {
        for (size_t i = 0; i < trace_values.size(); ++i) {
            std::cout << "  После шага " << i << ": " << trace_values[i] << "\n";
        }
    }
}

int main() {
    std::cout << "--- Лабораторная работа 10: Шаблонный класс MyPipeline ---\n\n";

    std::cout << "6.1. Демонстрация MyPipeline<int>\n";
    MyPipeline<int> int_pipeline;

    // Добавляем минимум 3 шага с лямбда-функциями
    int_pipeline.addStep("Увеличить на 10", [](int x) { return x + 10; });
    int_pipeline.addStep("Умножить на 2", [](int x) { return x * 2; });
    int_pipeline.addStep("Вычесть 5", [](int x) { return x - 5; });
    int_pipeline.addStep("Взять остаток от деления на 7", [](int x) { return x % 7; });

    std::cout << "Содержимое int_pipeline:\n" << int_pipeline;

    // Запускаем run
    int input_value_int = 3;
    int result_int = int_pipeline.run(input_value_int);
    std::cout << "\nРезультат run для входного значения " << input_value_int << ": " << result_int << "\n";

    // Запускаем trace
    std::vector<int> trace_int = int_pipeline.trace(input_value_int);
    printTrace(trace_int, "Результаты trace для того же значения");

    std::cout << "\n" << std::string(50, '-') << "\n\n";


    //6.2. Демонстрация MyPipeline<std::string>
    std::cout << "6.2. Демонстрация MyPipeline<std::string>\n";
    MyPipeline<std::string> string_pipeline;

    // Добавляем шаги для строк
    string_pipeline.addStep("Приветствие", [](std::string s) { return "Привет, " + s + "!"; });
    string_pipeline.addStep("Верхний регистр", [](std::string s) {
        for (char &c : s) c = std::toupper(c);
        return s;
    });
    string_pipeline.addStep("Добавить восклицание", [](std::string s) { return s + "!!!"; });

    std::cout << "Содержимое string_pipeline:\n" << string_pipeline;

    // Запускаем run
    std::string input_value_str = "мир";
    std::string result_str = string_pipeline.run(input_value_str);
    std::cout << "Результат run для входной строки \"" << input_value_str << "\": \"" << result_str << "\"\n";

    std::cout << "\n" << std::string(50, '-') << "\n\n";

    //6.3. Демонстрация исключения
    std::cout << "6.3. Демонстрация обработки исключений\n";

    // Демонстрация 1: std::out_of_range
    std::cout << "Тест 1: removeStep с недопустимым индексом...\n";
    try {
        MyPipeline<double> test_pipeline;
        test_pipeline.addStep("Шаг 1", [](double d) { return d * 2.0; });
        std::cout << "Конвейер создан. Пытаемся удалить шаг с индексом 100...\n";
        test_pipeline.removeStep(100); // Исключение
        std::cout << "Удаление прошло успешно (это сообщение не должно появиться).\n";
    } catch (const std::out_of_range& e) {
        std::cerr << "  Перехвачено исключение std::out_of_range: " << e.what() << "\n";
    } catch (...) {
        std::cerr << "  Перехвачено неизвестное исключение.\n";
    }

    std::cout << "\n";

    // Демонстрация 2: std::invalid_argument
    std::cout << "Тест 2: addStep с пустым именем...\n";
    try {
        MyPipeline<int> test_pipeline;
        std::cout << "Пытаемся добавить шаг с пустым именем...\n";
        test_pipeline.addStep("", [](int x) { return x + 1; }); // Исключение
        std::cout << "Шаг добавлен (это сообщение не должно появиться).\n";
    } catch (const std::invalid_argument& e) {
        std::cerr << "  Перехвачено исключение std::invalid_argument: " << e.what() << "\n";
    } catch (...) {
        std::cerr << "  Перехвачено неизвестное исключение.\n";
    }

    std::cout << "\nПрограмма завершена.\n";
    return 0;
}