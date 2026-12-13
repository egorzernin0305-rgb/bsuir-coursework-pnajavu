#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include "Person.h"
#include "Date.h"

// Сотрудник предприятия (2-й уровень наследования: Person -> Employee).
class Employee : public Person {
protected:
    int tabNumber_;     // табельный номер (уникальный)
    int positionId_;    // идентификатор должности (ссылка на справочник)
    int departmentId_;  // идентификатор подразделения (ссылка на справочник)
    Date hireDate_;     // дата приема на работу
    Date dismissalDate_;// дата увольнения (пустая, если работает)
    bool dismissed_;    // признак увольнения

public:
    Employee();  // пустой сотрудник (для чтения из файла)

    // Создаёт сотрудника. Табельный номер <= 0 или пустое ФИО - ValidationException.
    Employee(int tabNumber, const std::string& lastName,
             const std::string& firstName, const std::string& patronymic,
             const Date& birthDate, int positionId, int departmentId,
             const Date& hireDate);

    int getTabNumber() const;              // табельный номер
    int getPositionId() const;             // id должности
    int getDepartmentId() const;           // id подразделения
    const Date& getHireDate() const;       // дата приема
    const Date& getDismissalDate() const;  // дата увольнения (пустая, если не уволен)
    bool isDismissed() const;              // уволен ли сотрудник

    void setPositionId(int positionId);        // сменить должность
    void setDepartmentId(int departmentId);    // сменить подразделение

    // Оформляет увольнение: ставит признак и дату.
    // Если дата раньше даты приема или сотрудник уже уволен - ValidationException.
    void dismiss(const Date& date);

    // Отменяет увольнение (нужно для отката приказа): снимает признак и очищает дату.
    void restore();

    // Трудовой стаж на дату onDate (для уволенного - до даты увольнения).
    Experience calcExperience(const Date& onDate) const;

    std::string getRole() const override;            // "Сотрудник"
    void print(std::ostream& os) const override;     // печать карточки сотрудника

    // Создаёт копию объекта (нужна командам отмены для хранения прежнего состояния).
    virtual std::shared_ptr<Employee> clone() const;
};
