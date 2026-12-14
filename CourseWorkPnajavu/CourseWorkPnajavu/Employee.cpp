#include "Employee.h"
#include <ostream>
#include "Exceptions.h"

Employee::Employee()
    : Person(), tabNumber_(0), positionId_(0), departmentId_(0), dismissed_(false) {}

Employee::Employee(int tabNumber, const std::string& lastName,
                   const std::string& firstName, const std::string& patronymic,
                   const Date& birthDate, int positionId, int departmentId,
                   const Date& hireDate)
    : Person(lastName, firstName, patronymic, birthDate),
      tabNumber_(tabNumber), positionId_(positionId), departmentId_(departmentId),
      hireDate_(hireDate), dismissed_(false) {
    if (tabNumber <= 0) throw ValidationException("Табельный номер должен быть положительным");
    if (!birthDate.isEmpty() && !hireDate.isEmpty() && hireDate < birthDate)
        throw ValidationException("Дата приема раньше даты рождения");
}

int Employee::getTabNumber() const { return tabNumber_; }
int Employee::getPositionId() const { return positionId_; }
int Employee::getDepartmentId() const { return departmentId_; }
const Date& Employee::getHireDate() const { return hireDate_; }
const Date& Employee::getDismissalDate() const { return dismissalDate_; }
bool Employee::isDismissed() const { return dismissed_; }

void Employee::setPositionId(int positionId) { positionId_ = positionId; }
void Employee::setDepartmentId(int departmentId) { departmentId_ = departmentId; }

void Employee::dismiss(const Date& date) {
    if (dismissed_) throw ValidationException("Сотрудник уже уволен");
    if (date.isEmpty()) throw ValidationException("Не указана дата увольнения");
    if (date < hireDate_) throw ValidationException("Дата увольнения раньше даты приема");
    dismissed_ = true;
    dismissalDate_ = date;
}

void Employee::restore() {
    dismissed_ = false;
    dismissalDate_ = Date();
}

Experience Employee::calcExperience(const Date& onDate) const {
    Date end = onDate;
    if (dismissed_ && dismissalDate_ < end) end = dismissalDate_;
    if (end < hireDate_) return Experience{0, 0, 0};  // ещё не работал на эту дату
    return Date::difference(hireDate_, end);
}

std::string Employee::getRole() const { return "Сотрудник"; }

void Employee::print(std::ostream& os) const {
    Person::print(os);
    os << "Роль: " << getRole() << "\n";
    os << "Табельный номер: " << tabNumber_ << "\n";
    os << "Должность (id): " << positionId_ << "\n";
    os << "Подразделение (id): " << departmentId_ << "\n";
    os << "Дата приема: " << hireDate_ << "\n";
    if (dismissed_) os << "Уволен: " << dismissalDate_ << "\n";
    else os << "Статус: работает\n";
}

std::shared_ptr<Employee> Employee::clone() const {
    return std::make_shared<Employee>(*this);
}
