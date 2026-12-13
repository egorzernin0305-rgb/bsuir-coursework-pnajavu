#pragma once
#include <string>

// Должность (запись справочника positions.txt).
class Position {
private:
    int positionId_;     // идентификатор должности
    std::string title_;  // наименование должности

public:
    Position();  // пустая должность (для чтения из файла)

    // Создаёт должность. Пустое название или id <= 0 - ValidationException.
    Position(int positionId, const std::string& title);

    int getId() const;                    // идентификатор
    const std::string& getTitle() const;  // наименование
};
