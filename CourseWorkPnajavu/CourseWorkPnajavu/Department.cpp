#include "Department.h"
#include "Exceptions.h"

Department::Department() : departmentId_(0), headTabNumber_(0) {}

Department::Department(int departmentId, const std::string& name,
                       int headTabNumber, const std::string& phone)
    : departmentId_(departmentId), name_(name), headTabNumber_(headTabNumber), phone_(phone) {
    if (departmentId <= 0) throw ValidationException("Идентификатор подразделения должен быть положительным");
    if (name.empty()) throw ValidationException("Название подразделения не может быть пустым");
}

int Department::getId() const { return departmentId_; }
const std::string& Department::getName() const { return name_; }
int Department::getHeadTabNumber() const { return headTabNumber_; }
const std::string& Department::getPhone() const { return phone_; }

void Department::setHeadTabNumber(int headTabNumber) { headTabNumber_ = headTabNumber; }
