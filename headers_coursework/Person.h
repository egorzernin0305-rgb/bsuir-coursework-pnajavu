#pragma once
#include <iosfwd>
#include <string>
#include "Date.h"

// Базовый класс иерархии: человек с ФИО и датой рождения.
class Person {
protected:
    std::string lastName_;   // фамилия
    std::string firstName_;  // имя
    std::string patronymic_; // отчество
    Date birthDate_;         // дата рождения

public:
    Person();  // пустая персона

    // Создаёт персону. Пустые фамилия или имя - ValidationException.
    Person(const std::string& lastName, const std::string& firstName,
           const std::string& patronymic, const Date& birthDate);

    // Виртуальный деструктор: объекты наследников корректно удаляются
    // через указатель на Person.
    virtual ~Person() = default;

    const std::string& getLastName() const;    // фамилия
    const std::string& getFirstName() const;   // имя
    const std::string& getPatronymic() const;  // отчество
    const Date& getBirthDate() const;          // дата рождения

    // Меняет ФИО. Пустая фамилия или имя - ValidationException.
    void setName(const std::string& lastName, const std::string& firstName,
                 const std::string& patronymic);

    // Меняет дату рождения.
    void setBirthDate(const Date& birthDate);

    // Краткое ФИО: "Иванов И. И."
    std::string getFullName() const;

    // Роль для вывода. Переопределяется в наследниках (полиморфизм).
    virtual std::string getRole() const;  // "Персона"

    // Печатает данные в поток. Переопределяется в наследниках.
    virtual void print(std::ostream& os) const;
};
