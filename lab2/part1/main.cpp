// Главная программа первой части: меню для управления записями SIGN.
// Вспомогательные функции ниже читают целые числа и очищают поток ввода после ошибок.
// addSign() добавляет новую запись, editSign() изменяет выбранную запись.
// В main() меню повторяется, пока пользователь не выберет выход.
// Пункт 6 выводит сортированную копию списка, не меняя исходный порядок записей.

#include "headers/sign.h"
#include "headers/sign_list.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

// Сбрасывает состояние ошибки ввода и удаляет оставшиеся символы до конца строки.
void clearInput() {
    std::cin.clear(); // Снимаем флаг ошибки, чтобы поток снова мог читать данные.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Убираем остаток некорректной строки.
}

// Повторяет запрос, пока пользователь не введёт корректное целое число.
int readInt(const std::string& prompt) {
    int value; // Переменная для сохранения числа, введённого пользователем.

    while (true) { // Продолжаем запрос, пока ввод не станет корректным.
        std::cout << prompt;

        if (std::cin >> value) { // Проверяем, удалось ли прочитать целое число.
            clearInput(); // Убираем остаток строки после числа.
            return value; // Возвращаем введённое число.
        }

        std::cout << "Error: please enter an integer.\n"; // Сообщаем об ошибке ввода.
        clearInput(); // Очищаем поток перед повторным запросом.
    }
}

// Считывает новую запись и позицию вставки, затем добавляет её в список.
void addSign(SignList& list) {
    SIGN sign; // Создаём временную запись, которую заполним с клавиатуры.

    std::cin >> sign; // Перегруженный оператор >> считывает поля SIGN.

    if (!std::cin) {
        clearInput(); // Очищаем поток после ошибки.
        throw std::runtime_error("Failed to read person data.");
    }

    // Пользователь выбирает позицию, на которую нужно вставить запись.
    int position = readInt(
        "Enter insertion position (from 1 to " +
        std::to_string(list.getCount() + 1) + "): "
    );

    list.insertAt(position, sign); // Вставляем запись в указанную позицию без сортировки.

    std::cout << "Record added.\n"; // Сообщаем об успешном добавлении.
}

// Показывает записи, просит номер для редактирования и считывает новые данные.
void editSign(SignList& list) {
    if (list.isEmpty()) {
        std::cout << "The list is empty.\n"; // Сообщаем, что редактировать нечего.
        return;
    }

    list.printAll(); // Показываем записи в их текущем порядке.

    int position = readInt("Record number to edit: "); // Считываем номер редактируемой записи.

    SIGN sign; // Создаём объект для новых данных.
    std::cin >> sign; // Считываем обновлённые данные.

    if (!std::cin) {
        clearInput(); // Очищаем поток после ошибки ввода.
        throw std::runtime_error("Failed to read updated data.");
    }

    list.editAt(position, sign); // Заменяем запись, сохраняя её прежнее положение.

    std::cout << "Record updated.\n"; // Сообщаем об успешном редактировании.
}

} // namespace

// Точка входа: создаёт список и запускает меню до команды выхода.
int main() {
    SignList signs; // Создаём динамический список людей для работы меню.

    int choice = -1; // Переменная хранит выбранный пользователем пункт меню.

    do {
        // Меню повторяется, пока пользователь не выберет пункт 0.
        std::cout << "\n========== PART 1. STANDARD STREAMS (SIGN) ==========\n"
                  << "1. Add a person\n"
                  << "2. Edit a record\n"
                  << "3. Delete a record\n"
                  << "4. Display all records\n"
                  << "5. Find a person by surname\n"
                  << "6. Display records sorted by date of birth\n"
                  << "0. Exit\n";

        choice = readInt("Your choice: "); // Получаем номер действия из меню.

        try {
            switch (choice) { // Выполняем действие согласно выбранному пункту.

            case 1:
                addSign(signs); // Запускаем добавление новой записи.
                break;

            case 2:
                editSign(signs); // Запускаем редактирование выбранной записи.
                break;

            case 3:
                if (signs.isEmpty()) {
                    std::cout << "The list is empty.\n"; // Если список пуст, удалять нечего.
                    break;
                }

                signs.printAll(); // Показываем список в текущем порядке.

                // Удаляем запись по номеру, введённому пользователем.
                signs.removeAt(readInt("Record number to delete: "));

                std::cout << "Record deleted.\n"; // Сообщаем об успешном удалении.
                break;

            case 4:
                signs.printAll(); // Обычный вывод: порядок записей не сортируется.
                break;

            case 5: {
                std::string surname; // Переменная для фамилии, по которой выполняется поиск.

                std::cout << "Enter surname to search: ";
                std::getline(std::cin, surname); // Читаем фамилию целиком, включая возможные пробелы.

                if (!signs.findBySurname(surname)) {
                    // Если совпадений нет, сообщаем об этом.
                    std::cout << "No person with that surname was found.\n";
                }

                break;
            }

            case 6:
                // Выводим отсортированную копию, не изменяя исходный массив.
                signs.printSortedByBirthday();

                std::cout << "Sorted display completed. Original record order was preserved.\n";
                break;

            case 0:
                std::cout << "Exiting Part 1.\n"; // Сообщаем о завершении работы.
                break;

            default:
                std::cout << "Invalid menu option.\n"; // Обрабатываем неверный пункт меню.
            }

        } catch (const std::exception& error) {
            // Выводим сообщение, если операция завершилась исключением.
            std::cout << "Exception: " << error.what() << '\n';
        }

    } while (choice != 0); // Завершаем цикл меню только при выборе выхода.

    return 0; // Сообщаем операционной системе об успешном завершении.
}