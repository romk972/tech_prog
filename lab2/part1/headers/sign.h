
#pragma once

#include <iostream>
#include <string>

class SIGN {
private:
    std::string surname; // Фамилия человека.
    std::string name; // Имя человека.
    std::string zodiacSign; // Название знака зодиака.
    int birthday[3]; // day, month, year

public:
    SIGN(); // Конструктор без параметров задаёт значения по умолчанию.
    SIGN(const std::string& surname, const std::string& name, // Конструктор принимает все поля записи.
         const std::string& zodiacSign, int day, int month, int year);
    SIGN(const SIGN& other); // Создаёт копию другой записи.
    ~SIGN(); // Деструктор вызывается при уничтожении объекта.

    SIGN& operator=(const SIGN& other); // Копирует данные в уже существующий объект.

    const std::string& getSurname() const; // Возвращает фамилию без копирования строки.
    const std::string& getName() const;
    const std::string& getZodiacSign() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setSurname(const std::string& value); // Устанавливает фамилию с проверкой.
    void setName(const std::string& value);
    void setZodiacSign(const std::string& value);
    void setBirthday(int day, int month, int year); // Устанавливает дату после проверки корректности.

    friend std::istream& operator>>(std::istream& in, SIGN& sign); // Позволяет вводить запись через cin.
    friend std::ostream& operator<<(std::ostream& out, const SIGN& sign); // Позволяет выводить запись через cout.
};
