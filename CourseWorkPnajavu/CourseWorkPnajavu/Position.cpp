#include "Position.h"
#include "Exceptions.h"

Position::Position() : positionId_(0) {}

Position::Position(int positionId, const std::string& title)
    : positionId_(positionId), title_(title) {
    if (positionId <= 0) throw ValidationException("Идентификатор должности должен быть положительным");
    if (title.empty()) throw ValidationException("Название должности не может быть пустым");
}

int Position::getId() const { return positionId_; }
const std::string& Position::getTitle() const { return title_; }
