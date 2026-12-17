
#include "headers/text_processor.h"

#include <exception>
#include <iostream>
#include <string>

// Точка входа второй части: ввод имени файла, вызов анализа и печать результатов.
int main() {
    TextProcessor processor; // Создаём объект, который будет анализировать текст.
    std::string fileName; // Здесь хранится путь к текстовому файлу.
    std::string* longestWords = nullptr; // Указатель на динамический массив самых длинных слов.
    int* occurrences = nullptr; // Указатель на массив количества повторений соответствующих слов.
    int wordCount = 0; // Число различных слов максимальной длины.

    std::cout << "========== PART 2. FILE AND STRING STREAMS ==========\n"
              << "Enter text file name (for example, text.txt): ";
    std::getline(std::cin, fileName); // Считываем путь целиком, чтобы поддерживать пробелы.

    // try/catch позволяет обработать проблемы с файлом и другие исключения.
    try {
        processor.findLongestWords(fileName, longestWords, occurrences, wordCount); // Запускаем поиск самых длинных слов.
        std::cout << "Longest word length: " << longestWords[0].size() << '\n';
        std::cout << "Longest words and their occurrences:\n";
        for (int i = 0; i < wordCount; ++i) { // Выводим каждое найденное слово и его счётчик.
            std::cout << "- " << longestWords[i]
                      << ": " << occurrences[i] << " occurrence(s)\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << '\n';
        // Освобождаем оба динамических массива, выделенных обработчиком.
        delete[] longestWords; // Освобождаем память массива слов при ошибке или после вывода.
        delete[] occurrences; // Освобождаем память массива счётчиков.
        return 1;
    }

    delete[] longestWords;
    delete[] occurrences;
    return 0; // Завершаем программу с кодом успешного выполнения.
}
