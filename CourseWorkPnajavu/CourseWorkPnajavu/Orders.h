#pragma once
#include <memory>
#include <string>
#include "Order.h"
#include "Employee.h"

// ---------- Приказ о приеме на работу ----------
class HireOrder : public Order {
private:
    std::shared_ptr<Employee> employee_;  // принимаемый сотрудник

public:
    HireOrder(int number, const Date& date, std::shared_ptr<Employee> employee);
    std::shared_ptr<Employee> getEmployee() const;  // принимаемый сотрудник (нужен для записи в файл)

    std::string getType() const override;         // "Прием"
    void apply(PersonnelDatabase& db) override;   // проверяет должность/подразделение и добавляет сотрудника
    void revert(PersonnelDatabase& db) override;  // удаляет принятого сотрудника
    std::string describe() const override;        // "Приказ №N от ДД.ММ.ГГГГ: прием Иванов И. И."
};

// ---------- Приказ о переводе ----------
class TransferOrder : public Order {
private:
    int newPositionId_;      // новая должность
    int newDepartmentId_;    // новое подразделение
    int oldPositionId_;      // прежняя должность (запоминается в apply)
    int oldDepartmentId_;    // прежнее подразделение (запоминается в apply)

public:
    TransferOrder(int number, const Date& date, int tabNumber,
                  int newPositionId, int newDepartmentId);
    int getNewPositionId() const;     // новая должность (для записи в файл)
    int getNewDepartmentId() const;   // новое подразделение (для записи в файл)

    std::string getType() const override;         // "Перевод"
    void apply(PersonnelDatabase& db) override;   // запоминает старые значения, ставит новые
                                                  // (IntegrityException, если их нет в справочниках)
    void revert(PersonnelDatabase& db) override;  // возвращает прежние должность и подразделение
    std::string describe() const override;
};

// ---------- Приказ об увольнении ----------
class DismissalOrder : public Order {
private:
    std::string reason_;  // основание увольнения

public:
    DismissalOrder(int number, const Date& date, int tabNumber,
                   const std::string& reason);

    std::string getType() const override;         // "Увольнение"
    void apply(PersonnelDatabase& db) override;   // вызывает Employee::dismiss(date)
    void revert(PersonnelDatabase& db) override;  // вызывает Employee::restore()
    std::string describe() const override;
    const std::string& getReason() const;         // основание увольнения
};
