#pragma once
#include <memory>
#include <string>
#include "Employee.h"
#include "Order.h"
#include "PersonnelDatabase.h"

// Абстрактная команда (шаблон "Команда"): действие, которое можно выполнить и отменить.
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;                   // выполнить действие
    virtual void undo() = 0;                      // отменить действие
    virtual std::string description() const = 0;  // описание для журнала операций
};

// ---------- Оформление приказа (приём / перевод / увольнение) ----------
class ApplyOrderCommand : public Command {
private:
    PersonnelDatabase& db_;
    std::shared_ptr<Order> order_;  // оформляемый приказ

public:
    ApplyOrderCommand(PersonnelDatabase& db, std::shared_ptr<Order> order);
    void execute() override;  // order_->apply(db_) и добавление приказа в журнал
    void undo() override;     // order_->revert(db_) и удаление приказа из журнала
    std::string description() const override;
};

// ---------- Редактирование сотрудника ----------
class EditEmployeeCommand : public Command {
private:
    PersonnelDatabase& db_;
    std::shared_ptr<Employee> before_;  // состояние до изменения (запоминается в execute)
    std::shared_ptr<Employee> after_;   // состояние после изменения

public:
    EditEmployeeCommand(PersonnelDatabase& db, std::shared_ptr<Employee> updated);
    void execute() override;  // запоминает копию старого, ставит новое состояние
    void undo() override;     // возвращает прежнее состояние
    std::string description() const override;
};

// ---------- Удаление сотрудника ----------
class DeleteEmployeeCommand : public Command {
private:
    PersonnelDatabase& db_;
    std::shared_ptr<Employee> removed_;  // удалённый сотрудник (для восстановления)

public:
    DeleteEmployeeCommand(PersonnelDatabase& db, int tabNumber);
    void execute() override;  // запоминает сотрудника и удаляет его из базы
    void undo() override;     // возвращает сотрудника в базу
    std::string description() const override;
};
