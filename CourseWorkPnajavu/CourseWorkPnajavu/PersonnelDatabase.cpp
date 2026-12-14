#include "PersonnelDatabase.h"
#include <algorithm>
#include "Exceptions.h"

namespace {
// Индекс сотрудника в векторе или -1.
int indexOf(const std::vector<std::shared_ptr<Employee>>& v, int tabNumber) {
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i]->getTabNumber() == tabNumber) return static_cast<int>(i);
    return -1;
}
}  // namespace

PersonnelDatabase::PersonnelDatabase() : nextOrderNumber_(1) {}

// ---------------- сотрудники ----------------
void PersonnelDatabase::addEmployee(std::shared_ptr<Employee> employee) {
    if (!employee) throw ValidationException("Сотрудник не задан");
    if (indexOf(employees_, employee->getTabNumber()) != -1)
        throw IntegrityException("Сотрудник с табельным номером " +
                                 std::to_string(employee->getTabNumber()) + " уже существует");
    checkReferences(employee->getDepartmentId(), employee->getPositionId());
    employees_.push_back(employee);
}

void PersonnelDatabase::removeEmployee(int tabNumber) {
    int i = indexOf(employees_, tabNumber);
    if (i == -1)
        throw NotFoundException("Сотрудник с табельным номером " + std::to_string(tabNumber) + " не найден");
    employees_.erase(employees_.begin() + i);
}

void PersonnelDatabase::replaceEmployee(int tabNumber, std::shared_ptr<Employee> employee) {
    if (!employee) throw ValidationException("Сотрудник не задан");
    if (employee->getTabNumber() != tabNumber)
        throw ValidationException("Табельный номер при замене менять нельзя");
    int i = indexOf(employees_, tabNumber);
    if (i == -1)
        throw NotFoundException("Сотрудник с табельным номером " + std::to_string(tabNumber) + " не найден");
    checkReferences(employee->getDepartmentId(), employee->getPositionId());
    employees_[i] = employee;
}

std::shared_ptr<Employee> PersonnelDatabase::findByTabNumber(int tabNumber) const {
    int i = indexOf(employees_, tabNumber);
    if (i == -1)
        throw NotFoundException("Сотрудник с табельным номером " + std::to_string(tabNumber) + " не найден");
    return employees_[i];
}

std::vector<std::shared_ptr<Employee>> PersonnelDatabase::findByLastName(const std::string& lastName) const {
    std::vector<std::shared_ptr<Employee>> result;
    for (const auto& e : employees_)
        if (e->getLastName() == lastName) result.push_back(e);
    return result;
}

std::vector<std::shared_ptr<Employee>> PersonnelDatabase::filterByDepartment(int departmentId) const {
    std::vector<std::shared_ptr<Employee>> result;
    for (const auto& e : employees_)
        if (e->getDepartmentId() == departmentId) result.push_back(e);
    return result;
}

std::vector<std::shared_ptr<Employee>> PersonnelDatabase::filterByPosition(int positionId) const {
    std::vector<std::shared_ptr<Employee>> result;
    for (const auto& e : employees_)
        if (e->getPositionId() == positionId) result.push_back(e);
    return result;
}

void PersonnelDatabase::sortByLastName() {
    std::sort(employees_.begin(), employees_.end(),
              [](const std::shared_ptr<Employee>& a, const std::shared_ptr<Employee>& b) {
                  if (a->getLastName() != b->getLastName()) return a->getLastName() < b->getLastName();
                  if (a->getFirstName() != b->getFirstName()) return a->getFirstName() < b->getFirstName();
                  return a->getPatronymic() < b->getPatronymic();
              });
}

void PersonnelDatabase::sortByPosition() {
    auto titleOf = [this](const std::shared_ptr<Employee>& e) -> std::string {
        auto it = positions_.find(e->getPositionId());
        return it == positions_.end() ? std::string() : it->second.getTitle();
    };
    std::sort(employees_.begin(), employees_.end(),
              [&titleOf](const std::shared_ptr<Employee>& a, const std::shared_ptr<Employee>& b) {
                  return titleOf(a) < titleOf(b);
              });
}

void PersonnelDatabase::sortByExperience(const Date& onDate) {
    std::sort(employees_.begin(), employees_.end(),
              [&onDate](const std::shared_ptr<Employee>& a, const std::shared_ptr<Employee>& b) {
                  Experience x = a->calcExperience(onDate);
                  Experience y = b->calcExperience(onDate);
                  if (x.years != y.years) return x.years > y.years;
                  if (x.months != y.months) return x.months > y.months;
                  return x.days > y.days;  // от большего стажа к меньшему
              });
}

const std::vector<std::shared_ptr<Employee>>& PersonnelDatabase::getEmployees() const {
    return employees_;
}

// ---------------- справочники ----------------
void PersonnelDatabase::addDepartment(const Department& department) {
    if (departments_.count(department.getId()))
        throw IntegrityException("Подразделение с id " + std::to_string(department.getId()) + " уже существует");
    departments_[department.getId()] = department;
}

void PersonnelDatabase::removeDepartment(int departmentId) {
    if (!departments_.count(departmentId))
        throw NotFoundException("Подразделение с id " + std::to_string(departmentId) + " не найдено");
    for (const auto& e : employees_)
        if (e->getDepartmentId() == departmentId)
            throw IntegrityException("Нельзя удалить подразделение: в нём числятся сотрудники");
    departments_.erase(departmentId);
}

void PersonnelDatabase::addPosition(const Position& position) {
    if (positions_.count(position.getId()))
        throw IntegrityException("Должность с id " + std::to_string(position.getId()) + " уже существует");
    positions_[position.getId()] = position;
}

void PersonnelDatabase::removePosition(int positionId) {
    if (!positions_.count(positionId))
        throw NotFoundException("Должность с id " + std::to_string(positionId) + " не найдена");
    for (const auto& e : employees_)
        if (e->getPositionId() == positionId)
            throw IntegrityException("Нельзя удалить должность: она занята сотрудниками");
    positions_.erase(positionId);
}

const Department& PersonnelDatabase::getDepartment(int departmentId) const {
    auto it = departments_.find(departmentId);
    if (it == departments_.end())
        throw NotFoundException("Подразделение с id " + std::to_string(departmentId) + " не найдено");
    return it->second;
}

const Position& PersonnelDatabase::getPosition(int positionId) const {
    auto it = positions_.find(positionId);
    if (it == positions_.end())
        throw NotFoundException("Должность с id " + std::to_string(positionId) + " не найдена");
    return it->second;
}

const std::map<int, Department>& PersonnelDatabase::getDepartments() const { return departments_; }
const std::map<int, Position>& PersonnelDatabase::getPositions() const { return positions_; }

void PersonnelDatabase::checkReferences(int departmentId, int positionId) const {
    if (!departments_.count(departmentId))
        throw IntegrityException("Подразделения с id " + std::to_string(departmentId) + " не существует");
    if (!positions_.count(positionId))
        throw IntegrityException("Должности с id " + std::to_string(positionId) + " не существует");
}

// ---------------- приказы ----------------
void PersonnelDatabase::addOrder(std::shared_ptr<Order> order) {
    if (!order) throw ValidationException("Приказ не задан");
    orders_.pushBack(order);
    if (order->getNumber() >= nextOrderNumber_)  // нужно при загрузке из файла
        nextOrderNumber_ = order->getNumber() + 1;
}

void PersonnelDatabase::removeLastOrder() {
    if (orders_.empty()) throw NotFoundException("Журнал приказов пуст");
    List<std::shared_ptr<Order>>::Iterator it = orders_.begin();
    for (size_t i = 1; i < orders_.size(); ++i) ++it;  // доходим до последнего
    int number = (*it)->getNumber();
    orders_.erase(it);
    if (number == nextOrderNumber_ - 1) --nextOrderNumber_;  // номер снова свободен
}

int PersonnelDatabase::takeOrderNumber() { return nextOrderNumber_++; }

const List<std::shared_ptr<Order>>& PersonnelDatabase::getOrders() const { return orders_; }
