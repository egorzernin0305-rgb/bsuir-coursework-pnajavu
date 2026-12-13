#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "Date.h"
#include "Department.h"
#include "Employee.h"
#include "List.h"
#include "Order.h"
#include "Position.h"

// Хранилище всех данных программы + контроль целостности связей.
class PersonnelDatabase {
private:
    std::vector<std::shared_ptr<Employee>> employees_;  // сотрудники (Employee и Manager)
    std::map<int, Department> departments_;             // подразделения по id
    std::map<int, Position> positions_;                 // должности по id
    List<std::shared_ptr<Order>> orders_;               // журнал приказов
    int nextOrderNumber_;                               // номер следующего приказа

public:
    PersonnelDatabase();

    // ---------------- сотрудники ----------------

    // Добавляет сотрудника. Дубликат табельного номера или несуществующие
    // подразделение/должность - IntegrityException.
    void addEmployee(std::shared_ptr<Employee> employee);

    // Удаляет сотрудника. Нет такого - NotFoundException.
    void removeEmployee(int tabNumber);

    // Заменяет данные сотрудника по табельному номеру (для редактирования и отмены).
    void replaceEmployee(int tabNumber, std::shared_ptr<Employee> employee);

    // Поиск по табельному номеру. Не найден - NotFoundException.
    std::shared_ptr<Employee> findByTabNumber(int tabNumber) const;

    // Поиск по фамилии (может вернуть несколько).
    std::vector<std::shared_ptr<Employee>> findByLastName(const std::string& lastName) const;

    // Фильтры по подразделению и должности.
    std::vector<std::shared_ptr<Employee>> filterByDepartment(int departmentId) const;
    std::vector<std::shared_ptr<Employee>> filterByPosition(int positionId) const;

    // Сортировки списка сотрудников.
    void sortByLastName();                       // по фамилии (std::sort)
    void sortByPosition();                       // по названию должности
    void sortByExperience(const Date& onDate);   // по стажу на дату (от большего к меньшему)

    const std::vector<std::shared_ptr<Employee>>& getEmployees() const;  // все сотрудники

    // ---------------- справочники ----------------

    void addDepartment(const Department& department);  // дубликат id - IntegrityException
    void removeDepartment(int departmentId);           // в подразделении есть сотрудники - IntegrityException
    void addPosition(const Position& position);        // дубликат id - IntegrityException
    void removePosition(int positionId);               // должность занята - IntegrityException

    const Department& getDepartment(int departmentId) const;  // нет записи - NotFoundException
    const Position& getPosition(int positionId) const;        // нет записи - NotFoundException
    const std::map<int, Department>& getDepartments() const;  // весь справочник подразделений
    const std::map<int, Position>& getPositions() const;      // весь справочник должностей

    // Проверяет, что подразделение и должность существуют (иначе IntegrityException).
    void checkReferences(int departmentId, int positionId) const;

    // ---------------- приказы ----------------

    void addOrder(std::shared_ptr<Order> order);  // добавляет приказ в конец журнала
    void removeLastOrder();                       // удаляет последний приказ (при отмене)
    int takeOrderNumber();                        // выдаёт следующий номер приказа
    const List<std::shared_ptr<Order>>& getOrders() const;  // журнал приказов
};
