#include "Date.h"
#include <cctype>
#include <cstdio>
#include <ctime>
#include <ostream>
#include <string>
#include "Exceptions.h"

namespace {
// Номер дня от фиксированной точки (для вычисления разности дат).
long dayNumber(const Date& d) {
    long y = d.getYear();
    long m = d.getMonth();
    long day = d.getDay();
    if (m <= 2) --y;
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe;
}
}  // namespace

Date::Date() : day_(0), month_(0), year_(0) {}

Date::Date(short day, short month, short year) : day_(day), month_(month), year_(year) {
    if (year < 1 || year > 9999)
        throw ValidationException("Некорректный год: " + std::to_string(year));
    if (month < 1 || month > 12)
        throw ValidationException("Некорректный месяц: " + std::to_string(month));
    if (day < 1 || day > daysInMonth(month, year))
        throw ValidationException("Такой даты не существует: " + std::to_string(day) + "." +
                                  std::to_string(month) + "." + std::to_string(year));
}

short Date::getDay() const { return day_; }
short Date::getMonth() const { return month_; }
short Date::getYear() const { return year_; }

bool Date::isEmpty() const { return day_ == 0 && month_ == 0 && year_ == 0; }

bool Date::isLeapYear(short year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

short Date::daysInMonth(short month, short year) {
    static const short days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
        throw ValidationException("Некорректный месяц: " + std::to_string(month));
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

Date Date::today() {
    std::time_t t = std::time(nullptr);
    std::tm lt;
    localtime_s(&lt, &t);
    return Date(static_cast<short>(lt.tm_mday), static_cast<short>(lt.tm_mon + 1),
                static_cast<short>(lt.tm_year + 1900));
}

Date Date::parse(const std::string& text) {
    const char* msg = "Дата должна быть в формате ДД.ММ.ГГГГ";
    if (text.size() != 10 || text[2] != '.' || text[5] != '.')
        throw ValidationException(msg);
    for (size_t i = 0; i < text.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) throw ValidationException(msg);
    }
    short d = static_cast<short>(std::stoi(text.substr(0, 2)));
    short m = static_cast<short>(std::stoi(text.substr(3, 2)));
    short y = static_cast<short>(std::stoi(text.substr(6, 4)));
    return Date(d, m, y);
}

Experience Date::difference(const Date& from, const Date& to) {
    if (to < from)
        throw ValidationException("Начальная дата позже конечной");

    // Сколько полных месяцев прошло между датами.
    int total = (to.year_ - from.year_) * 12 + (to.month_ - from.month_);
    if (to.day_ < from.day_) --total;

    // "Якорь" - дата from, сдвинутая на total месяцев (день обрезается до длины месяца).
    int m0 = from.month_ - 1 + total;
    short ay = static_cast<short>(from.year_ + m0 / 12);
    short am = static_cast<short>(m0 % 12 + 1);
    short ad = from.day_;
    short maxDay = daysInMonth(am, ay);
    if (ad > maxDay) ad = maxDay;
    Date anchor(ad, am, ay);

    Experience e;
    e.years = total / 12;
    e.months = total % 12;
    e.days = static_cast<int>(dayNumber(to) - dayNumber(anchor));
    return e;
}

std::string Date::toString() const {
    if (isEmpty()) return "";
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d", day_, month_, year_);
    return buf;
}

bool Date::operator<(const Date& other) const {
    if (year_ != other.year_) return year_ < other.year_;
    if (month_ != other.month_) return month_ < other.month_;
    return day_ < other.day_;
}

bool Date::operator==(const Date& other) const {
    return day_ == other.day_ && month_ == other.month_ && year_ == other.year_;
}

std::ostream& operator<<(std::ostream& os, const Date& d) {
    return os << d.toString();
}
