#pragma once
#include <memory>
#include <string>
#include "CommandManager.h"
#include "Date.h"
#include "PersonnelDatabase.h"

// Консольный интерфейс: меню, ввод данных, вывод таблиц, обработка исключений.
class ConsoleUI {
private:
    PersonnelDatabase db_;      // данные программы
    CommandManager commands_;   // история команд для отмены
    std::string dataDir_;       // каталог с файлами данных

    void showMainMenu() const;  // печатает главное меню

    void employeesMenu();       // просмотр, поиск, фильтры, сортировка
    void referencesMenu();      // справочники подразделений и должностей
    void ordersMenu();          // журнал приказов
    void reportsMenu();         // отчёты

    void hireEmployee();        // ввод данных и оформление приказа о приёме
    void transferEmployee();    // оформление приказа о переводе
    void dismissEmployee();     // оформление приказа об увольнении
    void editEmployee();        // редактирование сотрудника (EditEmployeeCommand)
    void deleteEmployee();      // удаление сотрудника (DeleteEmployeeCommand)
    // Выполняет команду через CommandManager и записывает её в journal.log.
    void runCommand(std::unique_ptr<Command> command);

    void undoLastAction();      // отмена последнего действия (commands_.undo())

    // Ввод с проверкой: повторяет запрос, пока пользователь не введёт корректное значение.
    static int readInt(const std::string& prompt);
    static std::string readString(const std::string& prompt);
    static Date readDate(const std::string& prompt);  // формат ДД.ММ.ГГГГ

public:
    // Загружает данные из dataDir (FileStorage::load).
    explicit ConsoleUI(const std::string& dataDir);

    // Главный цикл: показывает меню, вызывает обработчики, перехватывает HrException
    // и выводит сообщение об ошибке, не завершая программу. При выходе сохраняет данные.
    void run();
};
