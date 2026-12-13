
#pragma once

#include <string>

class TextProcessor {
public:
    TextProcessor(); // Конструктор сообщает о создании объекта обработчика.
    ~TextProcessor(); // Деструктор сообщает об уничтожении объекта.

   
    void findLongestWords(const std::string& fileName, // Анализирует файл и возвращает слова максимальной длины.
                          std::string*& longestWords, // Сюда передаётся динамический массив найденных слов.
                          int*& occurrences, // Сюда передаётся массив числа повторений каждого слова.
                          int& wordCount) const; // Возвращает количество разных самых длинных слов.
};
