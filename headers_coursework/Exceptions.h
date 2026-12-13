#pragma once
#include <stdexcept>
#include <string>

// Базовое исключение программы. Все остальные наследуются от него,
// поэтому в main/ConsoleUI достаточно ловить catch (const HrException&).
class HrException : public std::runtime_error {
public:
    explicit HrException(const std::string& message) : std::runtime_error(message) {}
};

// Некорректные данные: пустое ФИО, несуществующая дата, отрицательное число и т.п.
class ValidationException : public HrException {
public:
    explicit ValidationException(const std::string& message) : HrException(message) {}
};

// Запись не найдена: нет сотрудника с таким табельным номером, пустой стек отмены и т.п.
class NotFoundException : public HrException {
public:
    explicit NotFoundException(const std::string& message) : HrException(message) {}
};

// Нарушена целостность данных: ссылка на несуществующее подразделение/должность,
// удаление подразделения, в котором числятся сотрудники.
class IntegrityException : public HrException {
public:
    explicit IntegrityException(const std::string& message) : HrException(message) {}
};

// Ошибка работы с файлом: не открылся, повреждён, не удалось записать.
class FileException : public HrException {
public:
    explicit FileException(const std::string& message) : HrException(message) {}
};
