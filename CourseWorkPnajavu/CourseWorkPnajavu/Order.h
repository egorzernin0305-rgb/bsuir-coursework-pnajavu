#pragma once
#include <string>
#include "Date.h"

class PersonnelDatabase;  // опережающее объявление (чтобы не было циклических #include)

// Абстрактный приказ. Создать объект Order нельзя - только его наследников.
class Order {
protected:
    int number_;      // номер приказа
    Date date_;       // дата приказа
    int tabNumber_;   // табельный номер сотрудника, которого касается приказ

public:
    Order(int number, const Date& date, int tabNumber);
    virtual ~Order() = default;

    int getNumber() const;         // номер приказа
    const Date& getDate() const;   // дата приказа
    int getTabNumber() const;      // табельный номер сотрудника

    // Вид приказа для вывода: "Прием", "Перевод", "Увольнение".
    virtual std::string getType() const = 0;

    // Выполняет приказ над данными (изменяет базу).
    // Может выбросить NotFoundException / IntegrityException / ValidationException.
    virtual void apply(PersonnelDatabase& db) = 0;

    // Откатывает действие приказа (для отмены - Undo). Обратна apply().
    virtual void revert(PersonnelDatabase& db) = 0;

    // Текст для вывода в журнал приказов.
    virtual std::string describe() const = 0;
};
