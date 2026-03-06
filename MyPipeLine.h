#ifndef MY_PIPELINE_H
#define MY_PIPELINE_H

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>
#include <utility>

/**
 * @brief Шаблонный класс, реализующий конвейер обработки данных
 *
 * Позволяет последовательно применять набор функций (шагов) к значению типа T
 *
 * @tparam T Тип данных, обрабатываемых конвейером
 */
template<class T>
class MyPipeline {
private:
    /**
     * @brief Внутренняя структура, представляющая один шаг конвейера
     */
    struct Step {
        std::string name;                 // Имя шага
        std::function<T(const T&)> func; // Функция преобразования
    };

    std::vector<Step> steps; ///< Контейнер для хранения шагов

public:
    //4.1. Базовые методы
    /**
     * @brief Конструктор по умолчанию. Создает пустой конвейер
     */
    MyPipeline() = default;

    /**
     * @brief Возвращает количество шагов в конвейере
     * @return Количество шагов
     */
    size_t size() const {
        return steps.size();
    }

    /**
     * @brief Проверяет, пуст ли конвейер
     * @return true, если конвейер не содержит шагов, иначе false
     */
    bool empty() const {
        return steps.empty();
    }

    /**
     * @brief Удаляет все шаги из конвейера
     */
    void clear() {
        steps.clear();
    }


    //4.2. Добавление шага

    /**
     * @brief Добавляет новый шаг в конец конвейера
     *
     * @tparam F Тип вызываемого объекта (выводится компилятором)
     * @param name Имя шага. Не должно быть пустым
     * @param func Функция, лямбда или функтор, преобразующий T -> T
     * @throws std::invalid_argument Если name является пустой строкой
     */
    template<class F>
    void addStep(const std::string& name, F func) {
        if (name.empty()) {
            throw std::invalid_argument("Ошибка: Имя шага не может быть пустым.");
        }
        steps.push_back({name, std::function<T(const T&)>(func)});
    }

    //4.3. Удаление шага

    /**
     * @brief Удаляет шаг по его индексу
     *
     * @param index Индекс шага для удаления
     * @throws std::out_of_range Если индекс выходит за пределы [0, size())
     */
    void removeStep(size_t index) {
        if (index >= steps.size()) {
            throw std::out_of_range("Ошибка: Индекс шага вне допустимого диапазона.");
        }
        steps.erase(steps.begin() + index);
    }

    //4.4. Запуск конвейера
    /**
     * @brief Последовательно применяет все шаги конвейера к входному значению
     *
     * @param value Входное значение
     * @return Результат обработки после применения всех шагов
     */
    T run(T value) const {
        T current_value = value;
        for (const auto& step : steps) {
            current_value = step.func(current_value);
        }
        return current_value;
    }
    //4.5. Трассировка
    /**
     * @brief Выполняет трассировку конвейера
     *
     * Применяет шаги по очереди и сохраняет промежуточные результаты
     *
     * @param value Входное значение
     * @return Вектор, содержащий результат после каждого шага
     */
    std::vector<T> trace(T value) const {
        std::vector<T> results;
        results.reserve(steps.size()); 

        T current_value = value;
        for (const auto& step : steps) {
            current_value = step.func(current_value);
            results.push_back(current_value);
        }
        return results;
    }
    //5. Дружественная функция для вывода в поток

    /**
     * @brief Перегруженный оператор вывода для MyPipeline.
     *
     * @param os Выходной поток.
     * @param pipeline Объект конвейера для вывода.
     * @return Ссылка на выходной поток.
     */
    friend std::ostream& operator<<(std::ostream& os, const MyPipeline<T>& pipeline) {
        os << "MyPipeline (количество шагов: " << pipeline.size() << ")\n";
        if (pipeline.empty()) {
            os << "  [пусто]\n";
        } else {
            for (size_t i = 0; i < pipeline.steps.size(); ++i) {
                os << "  " << i << ") " << pipeline.steps[i].name << "\n";
            }
        }
        return os;
    }
};

#endif // MY_PIPELINE_H