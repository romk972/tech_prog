// Класс SignList хранит несколько объектов SIGN в обычном динамическом массиве.
// items — указатель на массив записей, count — текущее количество, capacity — вместимость.
// expand() увеличивает массив, когда в нём заканчивается свободное место.
// Методы позволяют добавлять, удалять, изменять, выводить и искать записи.
// Отдельный метод выводит копию списка, отсортированную по дате рождения,
// при этом исходный порядок записей не меняется.

#pragma once

#include "sign.h"
#include <string>

class SignList {
private:
    SIGN* items; // Указатель на динамический массив объектов SIGN.
    int count; // Количество реально сохранённых записей.
    int capacity; // Размер выделенного массива, то есть его вместимость.

    void expand(); // Увеличивает вместимость, когда массив заполнен.

public:
    SignList(); // Создаёт пустой список и выделяет начальную память.
    SignList(const SignList& other); // Создаёт независимую копию списка.
    ~SignList(); // Освобождает память динамического массива.

    SignList& operator=(const SignList& other); // Копирует содержимое другого списка.

    int getCount() const; // Возвращает число записей.
    bool isEmpty() const; // Проверяет, пуст ли список.

    // position is 1-based; a value from 1 to count + 1 is accepted.
    void insertAt(int position, const SIGN& sign); // Вставляет запись в указанную позицию.
    void removeAt(int position); // Удаляет запись по позиции.
    void editAt(int position, const SIGN& sign); // Изменяет запись на указанной позиции.

    void printAll() const; // Выводит записи в их текущем порядке.
    void printSortedByBirthday() const; // Выводит отсортированную копию без изменения исходного списка.

    bool findBySurname(const std::string& surname) const; // Ищет фамилию и возвращает true, если есть совпадение.
};