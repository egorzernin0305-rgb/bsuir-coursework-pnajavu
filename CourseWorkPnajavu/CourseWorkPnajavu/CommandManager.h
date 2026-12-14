#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include "Command.h"
#include "Stack.h"

// Выполняет команды и хранит их в стеке для отмены (Undo).
class CommandManager {
private:
    Stack<std::unique_ptr<Command>> history_;  // выполненные команды

public:
    // Выполняет команду и кладёт её в стек. Если execute() выбросил исключение,
    // команда в стек не попадает.
    void execute(std::unique_ptr<Command> command);

    // Отменяет последнюю команду (извлекает из стека и вызывает undo()).
    // Если стек пуст - NotFoundException.
    void undo();

    // Описание последней команды в стеке (пустая строка, если стек пуст).
    std::string lastDescription() const;

    bool canUndo() const;  // есть ли что отменять
    size_t depth() const;  // сколько команд в стеке
};
