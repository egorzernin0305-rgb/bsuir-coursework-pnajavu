#include "Command.h"
#include "Exceptions.h"

// ---------------- ApplyOrderCommand ----------------
ApplyOrderCommand::ApplyOrderCommand(PersonnelDatabase& db, std::shared_ptr<Order> order)
    : db_(db), order_(std::move(order)) {
    if (!order_) throw ValidationException("Приказ не задан");
}

void ApplyOrderCommand::execute() {
    order_->apply(db_);       // если выбросит исключение - в журнал приказ не попадёт
    db_.addOrder(order_);
}

void ApplyOrderCommand::undo() {
    order_->revert(db_);
    db_.removeLastOrder();
}

std::string ApplyOrderCommand::description() const { return order_->describe(); }

// ---------------- EditEmployeeCommand ----------------
EditEmployeeCommand::EditEmployeeCommand(PersonnelDatabase& db, std::shared_ptr<Employee> updated)
    : db_(db), after_(std::move(updated)) {
    if (!after_) throw ValidationException("Не указаны новые данные сотрудника");
}

void EditEmployeeCommand::execute() {
    int tab = after_->getTabNumber();
    before_ = db_.findByTabNumber(tab)->clone();  // копия прежнего состояния
    db_.replaceEmployee(tab, after_);
}

void EditEmployeeCommand::undo() {
    db_.replaceEmployee(before_->getTabNumber(), before_);
}

std::string EditEmployeeCommand::description() const {
    return "Редактирование сотрудника " + after_->getFullName() +
           " (таб. №" + std::to_string(after_->getTabNumber()) + ")";
}

// ---------------- DeleteEmployeeCommand ----------------
DeleteEmployeeCommand::DeleteEmployeeCommand(PersonnelDatabase& db, int tabNumber)
    : db_(db), removed_(db.findByTabNumber(tabNumber)) {}  // нет такого - NotFoundException

void DeleteEmployeeCommand::execute() {
    db_.removeEmployee(removed_->getTabNumber());
}

void DeleteEmployeeCommand::undo() {
    db_.addEmployee(removed_);
}

std::string DeleteEmployeeCommand::description() const {
    return "Удаление сотрудника " + removed_->getFullName() +
           " (таб. №" + std::to_string(removed_->getTabNumber()) + ")";
}
