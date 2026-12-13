#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include "Employee.h"

// Руководитель подразделения (3-й уровень: Person -> Employee -> Manager).
class Manager : public Employee {
private:
    int managedDepartmentId_;  // подразделение, которым руководит

public:
    Manager();  // пустой руководитель (для чтения из файла)

    // Создаёт руководителя на основе данных сотрудника.
    Manager(const Employee& base, int managedDepartmentId);

    int getManagedDepartmentId() const;                 // id подчинённого подразделения
    void setManagedDepartmentId(int departmentId);      // назначить другое подразделение

    std::string getRole() const override;               // "Руководитель"
    void print(std::ostream& os) const override;        // карточка + подразделение
    std::shared_ptr<Employee> clone() const override;   // копия именно Manager
};
