
#include "../headers/sign.h"
#include <limits>
#include <stdexcept>

namespace {
// Проверяет корректность даты, включая количество дней в месяце и високосный год.
bool validDate(int day, int month, int year) {
    if (year < 1 || month < 1 || month > 12 || day < 1) return false; // Отсекаем невозможные значения даты.
    // Обычное число дней в каждом месяце; для високосного февраля ниже будет 29.
    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1]; // Получаем максимальное число дней выбранного месяца.
    const bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0); // Проверяем правило високосного года.
    if (month == 2 && leap) maxDay = 29; // В високосном феврале 29 дней.
    return day <= maxDay; // День должен укладываться в диапазон месяца.
}
}

// Конструктор без параметров задаёт значения по умолчанию.
SIGN::SIGN() : surname(""), name(""), zodiacSign(""), birthday{1, 1, 2000} {
    std::cout << "[SIGN] Default constructor called.\n";
}

// Конструктор с параметрами инициализирует запись и проверяет входные данные.
SIGN::SIGN(const std::string& surnameValue, const std::string& nameValue,
           const std::string& zodiacValue, int day, int month, int year)
    : surname(surnameValue), name(nameValue), zodiacSign(zodiacValue),
      birthday{day, month, year} {
    if (!validDate(day, month, year)) { // Не создаём запись с некорректной датой.
        throw std::invalid_argument("Invalid date of birth.");
    }
    if (surname.empty() || name.empty() || zodiacSign.empty()) { // Обязательные текстовые поля не должны быть пустыми.
        throw std::invalid_argument("Surname, name, and zodiac sign must not be empty.");
    }
    std::cout << "[SIGN] Parameterized constructor called.\n";
}

// Конструктор копирования создаёт объект, копируя поля другого SIGN.
SIGN::SIGN(const SIGN& other)
    : surname(other.surname), name(other.name), zodiacSign(other.zodiacSign),
      birthday{other.birthday[0], other.birthday[1], other.birthday[2]} {
    std::cout << "[SIGN] Copy constructor called.\n";
}

// Деструктор сообщает об уничтожении объекта.
SIGN::~SIGN() {
    std::cout << "[SIGN] Destructor called for object " << surname << ".\n";
}

// Оператор присваивания копирует данные в уже существующий объект.
SIGN& SIGN::operator=(const SIGN& other) {
    if (this != &other) { // Проверяем, что объект не присваивается сам себе.
        surname = other.surname;
        name = other.name;
        zodiacSign = other.zodiacSign;
        for (int i = 0; i < 3; ++i) birthday[i] = other.birthday[i]; // Копируем день, месяц и год.
    }
    return *this;
}

const std::string& SIGN::getSurname() const { return surname; }
const std::string& SIGN::getName() const { return name; }
const std::string& SIGN::getZodiacSign() const { return zodiacSign; }
int SIGN::getDay() const { return birthday[0]; }
int SIGN::getMonth() const { return birthday[1]; }
int SIGN::getYear() const { return birthday[2]; }

void SIGN::setSurname(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Surname cannot be empty."); // Запрещаем пустую фамилию.
    surname = value;
}
void SIGN::setName(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Name cannot be empty."); // Запрещаем пустое имя.
    name = value;
}
void SIGN::setZodiacSign(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Zodiac sign cannot be empty."); // Запрещаем пустой знак зодиака.
    zodiacSign = value;
}
void SIGN::setBirthday(int day, int month, int year) {
    if (!validDate(day, month, year)) {
        throw std::invalid_argument("Invalid date of birth.");
    }
    birthday[0] = day; // Сохраняем день рождения.
    birthday[1] = month;
    birthday[2] = year;
}

// Перегруженный >> вводит поля записи из потока (обычно клавиатуры).
std::istream& operator>>(std::istream& in, SIGN& sign) {
    std::string surname, name, zodiac; // Временные строки для считываемых полей.
    int day, month, year; // Переменные для компонентов даты.

    std::cout << "Surname: ";
    in >> std::ws; // Удаляем пробельные символы перед чтением фамилии.
    std::getline(in, surname);
    std::cout << "Name: ";
    std::getline(in, name);
    std::cout << "Zodiac sign: ";
    std::getline(in, zodiac);
    std::cout << "Date of birth (day month year): ";
    if (!(in >> day >> month >> year)) return in;

    SIGN temporary(surname, name, zodiac, day, month, year); // Создаём временную запись с проверкой введённых данных.
    sign = temporary; // Переносим корректные данные во входной объект.
    return in;
}

// Перегруженный << выводит запись в поток (обычно консоль).
std::ostream& operator<<(std::ostream& out, const SIGN& sign) {
    out << sign.surname << " " << sign.name // Начинаем вывод фамилии и имени.
        << " | Zodiac sign: " << sign.zodiacSign
        << " | Date of birth: "
        << sign.birthday[0] << "." << sign.birthday[1] << "." << sign.birthday[2];
    return out;
}
