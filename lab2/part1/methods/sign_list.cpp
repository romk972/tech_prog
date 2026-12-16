// Реализация контейнера SignList на динамическом массиве без STL-контейнеров.
// Здесь выполняется копирование списка, освобождение памяти, расширение массива,
// вставка и удаление записей, печать и поиск по фамилии.
// Сортировка выполняется только для вывода копии, поэтому исходный порядок не меняется.

#include "../headers/sign_list.h"
#include <iostream>
#include <stdexcept>

// Создаёт список с небольшим начальным массивом и нулём записей.
SignList::SignList() : items(new SIGN[2]), count(0), capacity(2) {
    std::cout << "[SignList] Default constructor called.\n";
}

// Конструктор копирования выделяет отдельный массив и копирует записи.
SignList::SignList(const SignList& other)
    : items(new SIGN[other.capacity]), count(other.count), capacity(other.capacity) {
    for (int i = 0; i < count; ++i) {
        items[i] = other.items[i]; // Копируем все сохранённые записи.
    }

    std::cout << "[SignList] Copy constructor called.\n";
}

// Деструктор освобождает память динамического массива.
SignList::~SignList() {
    std::cout << "[SignList] Destructor called.\n";
    delete[] items; // Освобождаем память массива перед завершением работы.
}

// Оператор присваивания заменяет содержимое списка копией другого списка.
SignList& SignList::operator=(const SignList& other) {
    if (this != &other) { // Проверяем, что список не присваивается сам себе.
        SIGN* newItems = new SIGN[other.capacity]; // Выделяем память для копии.

        for (int i = 0; i < other.count; ++i) {
            newItems[i] = other.items[i]; // Копируем все записи.
        }

        delete[] items; // Освобождаем старый массив.
        items = newItems; // Подключаем новый массив.
        count = other.count; // Копируем количество записей.
        capacity = other.capacity; // Копируем вместимость массива.
    }

    return *this; // Возвращаем текущий объект.
}

// Удваивает вместимость массива и переносит в новый массив существующие записи.
void SignList::expand() {
    const int newCapacity = capacity * 2; // Увеличиваем вместимость в два раза.
    SIGN* newItems = new SIGN[newCapacity]; // Выделяем новый массив большего размера.

    for (int i = 0; i < count; ++i) {
        newItems[i] = items[i]; // Переносим записи, сохраняя их порядок.
    }

    delete[] items; // Освобождаем старый массив.
    items = newItems; // Устанавливаем новый массив.
    capacity = newCapacity; // Обновляем вместимость.
}

// Возвращает количество записей в списке.
int SignList::getCount() const {
    return count;
}

// Проверяет, пуст ли список.
bool SignList::isEmpty() const {
    return count == 0;
}

// Вставляет запись в указанную позицию (нумерация начинается с 1).
// После вставки список не сортируется, а сохраняет заданный порядок.
void SignList::insertAt(int position, const SIGN& sign) {
    if (position < 1 || position > count + 1) {
        // Проверяем допустимую позицию вставки.
        throw std::out_of_range("Insertion position is out of range.");
    }

    if (count == capacity) {
        expand(); // Увеличиваем массив, если в нём больше нет места.
    }

    const int index = position - 1; // Переводим номер пользователя в индекс массива с нуля.

    for (int i = count; i > index; --i) {
        items[i] = items[i - 1]; // Сдвигаем элементы вправо, освобождая место.
    }

    items[index] = sign; // Записываем новый объект на выбранную позицию.
    ++count; // Увеличиваем количество записей после вставки.
}

// Удаляет запись и сдвигает оставшиеся элементы, чтобы не было пустого места.
void SignList::removeAt(int position) {
    if (position < 1 || position > count) {
        // Проверяем, существует ли запись с таким номером.
        throw std::out_of_range("No record exists with this number.");
    }

    const int index = position - 1; // Переводим номер записи в индекс массива.

    for (int i = index; i < count - 1; ++i) {
        items[i] = items[i + 1]; // Сдвигаем последующие элементы влево.
    }

    --count; // Уменьшаем число записей после удаления.
}

// Заменяет запись по номеру, не меняя её положение в массиве.
void SignList::editAt(int position, const SIGN& sign) {
    if (position < 1 || position > count) {
        // Проверяем, существует ли запись с таким номером.
        throw std::out_of_range("No record exists with this number.");
    }

    items[position - 1] = sign; // Записываем обновлённые данные на прежнюю позицию.
}

// Выводит все записи с порядковыми номерами в текущем порядке массива.
// Эта функция не сортирует список и не изменяет его.
void SignList::printAll() const {
    if (count == 0) {
        std::cout << "The list is empty.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << i + 1 << ". " << items[i] << '\n'; // Выводим запись на её текущем месте.
    }
}

// Выводит записи по датам рождения, не изменяя исходный массив items.
// Для сортировки создаётся отдельная динамическая копия записей.
void SignList::printSortedByBirthday() const {
    if (count == 0) {
        std::cout << "The list is empty.\n";
        return;
    }

    SIGN* sortedItems = new SIGN[count]; // Создаём отдельный массив для отсортированной копии.

    for (int i = 0; i < count; ++i) {
        sortedItems[i] = items[i]; // Копируем исходные записи в новый массив.
    }

    // Сортировка пузырьком: сравниваем даты рождения соседних записей.
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            const SIGN& a = sortedItems[j]; // Первая запись сравниваемой пары.
            const SIGN& b = sortedItems[j + 1]; // Следующая запись в паре.

            // Проверяем, нужно ли поменять записи местами:
            // сначала сравниваем год, затем месяц, затем день.
            const bool greater =
                a.getYear() > b.getYear() ||
                (a.getYear() == b.getYear() && a.getMonth() > b.getMonth()) ||
                (a.getYear() == b.getYear() && a.getMonth() == b.getMonth()
                 && a.getDay() > b.getDay());

            if (greater) {
                SIGN temp(sortedItems[j]); // Создаём временную копию для обмена.
                sortedItems[j] = sortedItems[j + 1]; // Переносим следующую запись на текущее место.
                sortedItems[j + 1] = temp; // Ставим первую запись на следующее место.
            }
        }
    }

    // Выводим уже отсортированную копию.
    for (int i = 0; i < count; ++i) {
        std::cout << i + 1 << ". " << sortedItems[i] << '\n';
    }

    delete[] sortedItems; // Освобождаем временный массив после вывода.
}

// Ищет все совпадения фамилии, выводит найденные записи и возвращает true/false.
bool SignList::findBySurname(const std::string& surname) const {
    bool found = false; // Флаг показывает, найдено ли хотя бы одно совпадение.

    for (int i = 0; i < count; ++i) {
        if (items[i].getSurname() == surname) {
            // Сравниваем фамилию записи с фамилией, введённой пользователем.
            std::cout << items[i] << '\n';
            found = true; // Отмечаем, что совпадение найдено.
        }
    }

    return found; // Возвращаем результат поиска.
}