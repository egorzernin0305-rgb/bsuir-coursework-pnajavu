#include "CommandManager.h"
#include "Exceptions.h"

void CommandManager::execute(std::unique_ptr<Command> command) {
    if (!command) throw ValidationException("Команда не задана");
    command->execute();                      // если упадёт - в стек не попадёт
    history_.emplace() = std::move(command); // новый элемент на вершине стека (Stack.h)
}

void CommandManager::undo() {
    if (history_.empty()) throw NotFoundException("Нет действий для отмены");
    history_.at(1)->undo();   // позиция 1 - вершина стека
    history_.remove(1);       // убираем только после успешной отмены
}

std::string CommandManager::lastDescription() const {
    if (history_.empty()) return "";
    return history_.at(1)->description();
}

bool CommandManager::canUndo() const { return !history_.empty(); }

size_t CommandManager::depth() const { return history_.size(); }
