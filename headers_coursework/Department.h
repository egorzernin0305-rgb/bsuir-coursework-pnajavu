#pragma once
#include <string>

// Подразделение (запись справочника departments.txt).
class Department {
private:
    int departmentId_;    // идентификатор подразделения
    std::string name_;    // наименование
    int headTabNumber_;   // табельный номер руководителя (0 - не назначен)
    std::string phone_;   // контактный телефон

public:
    Department();  // пустое подразделение (для чтения из файла)

    // Создаёт подразделение. Пустое название или id <= 0 - ValidationException.
    Department(int departmentId, const std::string& name,
               int headTabNumber, const std::string& phone);

    int getId() const;                       // идентификатор
    const std::string& getName() const;      // наименование
    int getHeadTabNumber() const;            // табельный номер руководителя
    const std::string& getPhone() const;     // телефон

    void setHeadTabNumber(int headTabNumber);  // назначить руководителя
};
