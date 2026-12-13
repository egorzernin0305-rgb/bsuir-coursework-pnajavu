#pragma once
#include <iosfwd>
#include <string>

// Результат вычисления трудового стажа.
struct Experience {
    int years;   // полных лет
    int months;  // полных месяцев (0..11)
    int days;    // дней (0..30)
};

// Дата (день, месяц, год) с проверкой корректности.
class Date {
private:
    short day_;    // день месяца (1..31)
    short month_;  // месяц (1..12)
    short year_;   // год

public:
    // Пустая дата (0, 0, 0): означает "дата не задана" (например, не уволен).
    Date();

    // Создаёт дату. Если такой даты не существует (31.02.2026, месяц 13 и т.д.) -
    // выбрасывает ValidationException.
    Date(short day, short month, short year);

    short getDay() const;    // день
    short getMonth() const;  // месяц
    short getYear() const;   // год

    // true, если дата не задана (пустая).
    bool isEmpty() const;

    // true, если год високосный.
    static bool isLeapYear(short year);

    // Количество дней в месяце с учётом високосного года.
    static short daysInMonth(short month, short year);

    // Текущая системная дата.
    static Date today();

    // Разбирает строку "ДД.ММ.ГГГГ". При неверном формате или несуществующей дате -
    // ValidationException.
    static Date parse(const std::string& text);

    // Разность между датами from и to в годах, месяцах и днях (учитывает длину месяцев).
    // Если from > to - ValidationException.
    static Experience difference(const Date& from, const Date& to);

    // Преобразует дату в строку "ДД.ММ.ГГГГ" (для пустой даты - пустая строка).
    std::string toString() const;

    bool operator<(const Date& other) const;   // сравнение: раньше ли эта дата
    bool operator==(const Date& other) const;  // равенство дат

    // Вывод даты в поток: std::cout << date;
    friend std::ostream& operator<<(std::ostream& os, const Date& d);
};
