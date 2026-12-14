#include "Manager.h"
#include <ostream>
#include "Exceptions.h"

Manager::Manager() : Employee(), managedDepartmentId_(0) {}

Manager::Manager(const Employee& base, int managedDepartmentId)
    : Employee(base), managedDepartmentId_(managedDepartmentId) {
    if (managedDepartmentId <= 0)
        throw ValidationException("Некорректный идентификатор подразделения");
}

int Manager::getManagedDepartmentId() const { return managedDepartmentId_; }

void Manager::setManagedDepartmentId(int departmentId) {
    if (departmentId <= 0) throw ValidationException("Некорректный идентификатор подразделения");
    managedDepartmentId_ = departmentId;
}

std::string Manager::getRole() const { return "Руководитель"; }

void Manager::print(std::ostream& os) const {
    Employee::print(os);
    os << "Руководит подразделением (id): " << managedDepartmentId_ << "\n";
}

std::shared_ptr<Employee> Manager::clone() const {
    return std::make_shared<Manager>(*this);
}
