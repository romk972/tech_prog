
#include "../headers/text_processor.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
// Определяет, относится ли байт к слову: буква/цифра ASCII или байт UTF-8.
bool isWordByte(unsigned char c) {
    // UTF-8 bytes for non-ASCII letters are treated as part of a word.
    return std::isalnum(c) != 0 || c >= 128; // ASCII-цифры/буквы и байты UTF-8 считаются частью слова.
}

// Приводит ASCII-буквы к нижнему регистру для сравнения слов без учёта регистра.
std::string normalizeWord(const std::string& word) {
    std::string result = word; // Копируем слово, чтобы не менять исходный вариант для вывода.
    for (char& ch : result) { // Перебираем символы копии слова.
        const unsigned char value = static_cast<unsigned char>(ch); // Безопасно преобразуем символ для функций cctype.
        if (value < 128) {
            ch = static_cast<char>(std::tolower(value)); // Переводим ASCII-букву в нижний регистр.
        }
    }
    return result;
}
}

// Конструктор выводит сообщение о создании объекта обработчика.
TextProcessor::TextProcessor() {
    std::cout << "[TextProcessor] Constructor called.\n";
}

// Деструктор выводит сообщение при завершении жизни объекта.
TextProcessor::~TextProcessor() {
    std::cout << "[TextProcessor] Destructor called.\n";
}

void TextProcessor::findLongestWords(const std::string& fileName,
                                     std::string*& longestWords,
                                     int*& occurrences,
                                     int& wordCount) const {
    longestWords = nullptr; // Изначально массив слов ещё не выделен.
    occurrences = nullptr; // Изначально массив счётчиков ещё не выделен.
    wordCount = 0; // Пока ни одного подходящего слова не найдено.

    // Первый проход: читаем файл и определяем максимальную длину слова.
    std::ifstream file(fileName); // Открываем файл в режиме чтения.
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + fileName);
    }

    std::size_t maxLength = 0; // Хранит длину самого длинного слова, найденного на первом проходе.
    std::string current; // Накапливает символы текущего слова.
    // Вспомогательная lambda-функция завершает текущее слово и обновляет максимум.
    auto findMaximum = [&]() {
        if (!current.empty() && current.size() > maxLength) {
            maxLength = current.size();
        }
        current.clear(); // Обнуляем накопленное слово для следующего фрагмента текста.
    };

    char ch;
    while (file.get(ch)) { // Читаем файл посимвольно до конца.
        if (isWordByte(static_cast<unsigned char>(ch))) {
            current += ch; // Добавляем символ к текущему слову.
        } else {
            findMaximum();
        }
    }
    findMaximum();
    file.close(); // Закрываем файл после первого прохода.

    if (maxLength == 0) {
        throw std::runtime_error("No words were found in the file.");
    }

    // Второй проход: собираем разные слова максимальной длины и считаем их повторы.
    file.open(fileName);
    if (!file.is_open()) {
        throw std::runtime_error("Could not reopen file: " + fileName);
    }

    // Начальная вместимость динамических массивов; при заполнении они будут увеличены.
    int capacity = 4; // Начинаем с четырёх ячеек для слов и их счётчиков.
    longestWords = new std::string[capacity]; // Выделяем массив для слов.
    occurrences = new int[capacity]{}; // Выделяем и обнуляем массив счётчиков.

    // Обрабатывает накопленное слово: сравнивает его с уже найденными и увеличивает счётчик.
    auto collectWord = [&]() {
        if (current.empty()) return;
        if (current.size() == maxLength) {
            const std::string normalized = normalizeWord(current); // Нормализуем слово для сравнения без регистра.
            int index = 0; // Индекс поиска слова в уже собранном массиве.
            while (index < wordCount && normalizeWord(longestWords[index]) != normalized) { // Ищем такое же слово среди результатов.
                ++index;
            }

            if (index < wordCount) {
                ++occurrences[index]; // Увеличиваем число повторений уже известного слова.
            } else {
                // Если места больше нет, создаём массивы вдвое больше и копируем данные.
                if (wordCount == capacity) {
                    const int newCapacity = capacity * 2; // Удваиваем вместимость, когда массив заполнен.
                    std::string* newWords = new std::string[newCapacity]; // Создаём более вместительный массив слов.
                    int* newOccurrences = new int[newCapacity]{}; // Создаём массив счётчиков с нулевыми значениями.
                    for (int i = 0; i < wordCount; ++i) { // Переносим существующие результаты в новые массивы.
                        newWords[i] = longestWords[i];
                        newOccurrences[i] = occurrences[i];
                    }
                    delete[] longestWords;
                    delete[] occurrences;
                    longestWords = newWords;
                    occurrences = newOccurrences;
                    capacity = newCapacity;
                }
                longestWords[wordCount] = current; // Сохраняем оригинальное написание нового слова.
                occurrences[wordCount] = 1; // Первое найденное вхождение нового слова.
                ++wordCount; // Увеличиваем количество различных самых длинных слов.
            }
        }
        current.clear();
    };

    while (file.get(ch)) {
        if (isWordByte(static_cast<unsigned char>(ch))) {
            current += ch;
        } else {
            collectWord();
        }
    }
    collectWord();
}
