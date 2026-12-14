#include "Orders.h"
#include "Exceptions.h"
#include "PersonnelDatabase.h"

namespace {
// Общее начало текста приказа: "Приказ №N от ДД.ММ.ГГГГ: "
std::string prefix(const Order& o) {
    return "Приказ №" + std::to_string(o.getNumber()) + " от " + o.getDate().toString() + ": ";
}
}  // namespace

// ---------------- HireOrder ----------------
HireOrder::HireOrder(int number, const Date& date, std::shared_ptr<Employee> employee)
    : Order(number, date, employee ? employee->getTabNumber() : 0),
      employee_(std::move(employee)) {
    if (!employee_) throw ValidationException("В приказе о приеме не указан сотрудник");
}

std::shared_ptr<Employee> HireOrder::getEmployee() const { return employee_; }

std::string HireOrder::getType() const { return "Прием"; }

void HireOrder::apply(PersonnelDatabase& db) {
    db.checkReferences(employee_->getDepartmentId(), employee_->getPositionId());
    db.addEmployee(employee_);
}

void HireOrder::revert(PersonnelDatabase& db) {
    db.removeEmployee(employee_->getTabNumber());
}

std::string HireOrder::describe() const {
    return prefix(*this) + "прием " + employee_->getFullName() +
           " (таб. №" + std::to_string(tabNumber_) + ")";
}

// ---------------- TransferOrder ----------------
TransferOrder::TransferOrder(int number, const Date& date, int tabNumber,
                             int newPositionId, int newDepartmentId)
    : Order(number, date, tabNumber),
      newPositionId_(newPositionId), newDepartmentId_(newDepartmentId),
      oldPositionId_(0), oldDepartmentId_(0) {}

int TransferOrder::getNewPositionId() const { return newPositionId_; }
int TransferOrder::getNewDepartmentId() const { return newDepartmentId_; }

std::string TransferOrder::getType() const { return "Перевод"; }

void TransferOrder::apply(PersonnelDatabase& db) {
    std::shared_ptr<Employee> emp = db.findByTabNumber(tabNumber_);
    if (emp->isDismissed())
        throw ValidationException("Нельзя перевести уволенного сотрудника");
    if (date_ < emp->getHireDate())
        throw ValidationException("Дата приказа раньше даты приема сотрудника");
    db.checkReferences(newDepartmentId_, newPositionId_);

    oldPositionId_ = emp->getPositionId();
    oldDepartmentId_ = emp->getDepartmentId();
    emp->setPositionId(newPositionId_);
    emp->setDepartmentId(newDepartmentId_);
}

void TransferOrder::revert(PersonnelDatabase& db) {
    std::shared_ptr<Employee> emp = db.findByTabNumber(tabNumber_);
    emp->setPositionId(oldPositionId_);
    emp->setDepartmentId(oldDepartmentId_);
}

std::string TransferOrder::describe() const {
    return prefix(*this) + "перевод сотрудника (таб. №" + std::to_string(tabNumber_) +
           ") на должность №" + std::to_string(newPositionId_) +
           ", подразделение №" + std::to_string(newDepartmentId_);
}

// ---------------- DismissalOrder ----------------
DismissalOrder::DismissalOrder(int number, const Date& date, int tabNumber,
                               const std::string& reason)
    : Order(number, date, tabNumber), reason_(reason) {
    if (reason.empty()) throw ValidationException("Не указано основание увольнения");
}

std::string DismissalOrder::getType() const { return "Увольнение"; }

void DismissalOrder::apply(PersonnelDatabase& db) {
    db.findByTabNumber(tabNumber_)->dismiss(date_);
}

void DismissalOrder::revert(PersonnelDatabase& db) {
    db.findByTabNumber(tabNumber_)->restore();
}

std::string DismissalOrder::describe() const {
    return prefix(*this) + "увольнение сотрудника (таб. №" + std::to_string(tabNumber_) +
           "), основание: " + reason_;
}

const std::string& DismissalOrder::getReason() const { return reason_; }
