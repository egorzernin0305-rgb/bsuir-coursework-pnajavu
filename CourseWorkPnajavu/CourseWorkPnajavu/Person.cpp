#include "Person.h"
#include <ostream>
#include "Exceptions.h"

namespace {
// Первая буква строки в UTF-8 (кириллица занимает 2 байта).
std::string firstLetter(const std::string& s) {
    if (s.empty()) return "";
    unsigned char c = static_cast<unsigned char>(s[0]);
    size_t n = 1;
    if (c >= 0xF0) n = 4;
    else if (c >= 0xE0) n = 3;
    else if (c >= 0xC0) n = 2;
    return s.substr(0, n);
}
}  // namespace

Person::Person() {}

Person::Person(const std::string& lastName, const std::string& firstName,
               const std::string& patronymic, const Date& birthDate)
    : lastName_(lastName), firstName_(firstName), patronymic_(patronymic), birthDate_(birthDate) {
    if (lastName.empty()) throw ValidationException("Фамилия не может быть пустой");
    if (firstName.empty()) throw ValidationException("Имя не может быть пустым");
}

const std::string& Person::getLastName() const { return lastName_; }
const std::string& Person::getFirstName() const { return firstName_; }
const std::string& Person::getPatronymic() const { return patronymic_; }
const Date& Person::getBirthDate() const { return birthDate_; }

void Person::setName(const std::string& lastName, const std::string& firstName,
                     const std::string& patronymic) {
    if (lastName.empty()) throw ValidationException("Фамилия не может быть пустой");
    if (firstName.empty()) throw ValidationException("Имя не может быть пустым");
    lastName_ = lastName;
    firstName_ = firstName;
    patronymic_ = patronymic;
}

void Person::setBirthDate(const Date& birthDate) { birthDate_ = birthDate; }

std::string Person::getFullName() const {
    std::string result = lastName_ + " " + firstLetter(firstName_) + ".";
    if (!patronymic_.empty()) result += " " + firstLetter(patronymic_) + ".";
    return result;
}

std::string Person::getRole() const { return "Персона"; }

void Person::print(std::ostream& os) const {
    os << "ФИО: " << lastName_ << " " << firstName_;
    if (!patronymic_.empty()) os << " " << patronymic_;
    os << "\n";
    os << "Дата рождения: " << birthDate_ << "\n";
}
