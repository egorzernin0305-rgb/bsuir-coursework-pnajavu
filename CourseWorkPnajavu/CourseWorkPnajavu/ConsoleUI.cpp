#include "ConsoleUI.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include "Command.h"
#include "Exceptions.h"
#include "FileStorage.h"
#include "List.h"
#include "Manager.h"
#include "Orders.h"
#include "ReportGenerator.h"

#ifdef _WIN32
#include <direct.h>
static void makeDir(const std::string& path) { _mkdir(path.c_str()); }
#else
#include <sys/stat.h>
static void makeDir(const std::string& path) { mkdir(path.c_str(), 0755); }
#endif

namespace {

// ---------- вспомогательные функции ----------
std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

// Длина строки в символах (а не в байтах) - нужно для ровных колонок с кириллицей.
size_t utf8Length(const std::string& s) {
    size_t n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++n;
    return n;
}

std::string pad(const std::string& s, size_t width) {
    size_t n = utf8Length(s);
    return n >= width ? s + " " : s + std::string(width - n, ' ');
}

// Строка из ввода; пустая строка допустима (используется при редактировании).
std::string readLineRaw(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("Ввод завершён");
    return trim(line);
}

int parseInt(const std::string& text) {
    try {
        size_t pos = 0;
        int v = std::stoi(text, &pos);
        if (pos != text.size()) throw ValidationException("Введите целое число");
        return v;
    } catch (const std::logic_error&) {
        throw ValidationException("Введите целое число");
    }
}

std::string experienceText(const Experience& e) {
    return std::to_string(e.years) + " г. " + std::to_string(e.months) + " мес. " +
           std::to_string(e.days) + " дн.";
}

std::string positionTitle(const PersonnelDatabase& db, int id) {
    auto it = db.getPositions().find(id);
    return it == db.getPositions().end() ? "id " + std::to_string(id) : it->second.getTitle();
}

std::string departmentName(const PersonnelDatabase& db, int id) {
    auto it = db.getDepartments().find(id);
    return it == db.getDepartments().end() ? "id " + std::to_string(id) : it->second.getName();
}

void printDepartments(const PersonnelDatabase& db) {
    if (db.getDepartments().empty()) {
        std::cout << "Справочник подразделений пуст.\n";
        return;
    }
    std::cout << pad("id", 5) << pad("Наименование", 30) << pad("Руководитель (таб.)", 21) << "Телефон\n";
    for (const auto& item : db.getDepartments()) {
        const Department& d = item.second;
        std::cout << pad(std::to_string(d.getId()), 5) << pad(d.getName(), 30)
                  << pad(d.getHeadTabNumber() == 0 ? "-" : std::to_string(d.getHeadTabNumber()), 21)
                  << d.getPhone() << "\n";
    }
}

void printPositions(const PersonnelDatabase& db) {
    if (db.getPositions().empty()) {
        std::cout << "Справочник должностей пуст.\n";
        return;
    }
    std::cout << pad("id", 5) << "Наименование\n";
    for (const auto& item : db.getPositions())
        std::cout << pad(std::to_string(item.second.getId()), 5) << item.second.getTitle() << "\n";
}

void printEmployees(const PersonnelDatabase& db, const std::vector<std::shared_ptr<Employee>>& list) {
    if (list.empty()) {
        std::cout << "Список пуст.\n";
        return;
    }
    Date today = Date::today();
    std::cout << pad("Таб.№", 7) << pad("ФИО", 22) << pad("Роль", 24) << pad("Должность", 22)
              << pad("Подразделение", 22) << "Стаж\n";
    std::cout << std::string(110, '-') << "\n";
    for (const auto& e : list) {
        std::string role = e->getRole() + (e->isDismissed() ? " (уволен)" : "");
        std::cout << pad(std::to_string(e->getTabNumber()), 7) << pad(e->getFullName(), 22)
                  << pad(role, 24) << pad(positionTitle(db, e->getPositionId()), 22)
                  << pad(departmentName(db, e->getDepartmentId()), 22)
                  << experienceText(e->calcExperience(today)) << "\n";
    }
    std::cout << "Всего: " << list.size() << "\n";
}

}  // namespace

// ======================= ввод =======================
int ConsoleUI::readInt(const std::string& prompt) {
    while (true) {
        std::string line = readLineRaw(prompt);
        try {
            return parseInt(line);
        } catch (const ValidationException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

std::string ConsoleUI::readString(const std::string& prompt) {
    while (true) {
        std::string line = readLineRaw(prompt);
        if (!line.empty()) return line;
        std::cout << "Ошибка: строка не может быть пустой.\n";
    }
}

Date ConsoleUI::readDate(const std::string& prompt) {
    while (true) {
        std::string line = readLineRaw(prompt);
        try {
            return Date::parse(line);
        } catch (const ValidationException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

// ======================= запуск =======================
ConsoleUI::ConsoleUI(const std::string& dataDir) : dataDir_(dataDir) {
    FileStorage::load(db_, dataDir_);
}

void ConsoleUI::showMainMenu() const {
    std::cout << "\n===== КАДРОВЫЙ УЧЕТ НА МАЛОМ ПРЕДПРИЯТИИ =====\n"
              << " 1. Сотрудники (просмотр, поиск, сортировка)\n"
              << " 2. Справочники (подразделения, должности)\n"
              << " 3. Журнал приказов\n"
              << " 4. Отчёты\n"
              << " 5. Принять на работу\n"
              << " 6. Перевести сотрудника\n"
              << " 7. Уволить сотрудника\n"
              << " 8. Редактировать сотрудника\n"
              << " 9. Удалить сотрудника\n"
              << "10. Отменить последнее действие (Undo)\n"
              << " 0. Выход\n";
}

void ConsoleUI::run() {
    bool exit = false;
    while (!exit) {
        try {
            showMainMenu();
            switch (readInt("Выбор: ")) {
                case 1: employeesMenu(); break;
                case 2: referencesMenu(); break;
                case 3: ordersMenu(); break;
                case 4: reportsMenu(); break;
                case 5: hireEmployee(); break;
                case 6: transferEmployee(); break;
                case 7: dismissEmployee(); break;
                case 8: editEmployee(); break;
                case 9: deleteEmployee(); break;
                case 10: undoLastAction(); break;
                case 0: exit = true; break;
                default: std::cout << "Нет такого пункта меню.\n";
            }
        } catch (const HrException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";  // программа продолжает работу
        } catch (const std::runtime_error&) {
            exit = true;  // ввод закончился (Ctrl+Z / Ctrl+D)
        }
    }

    try {
        FileStorage::save(db_, dataDir_);
        std::cout << "Данные сохранены в каталог " << dataDir_ << ". До свидания!\n";
    } catch (const HrException& e) {
        std::cout << "Ошибка сохранения: " << e.what() << "\n";
    }
}

void ConsoleUI::runCommand(std::unique_ptr<Command> command) {
    std::string text = command->description();   // описание берём до передачи команды
    commands_.execute(std::move(command));       // выполнение + запись в стек отмены
    FileStorage::appendJournal(dataDir_, text);  // запись в journal.log
    std::cout << "Выполнено: " << text << "\n";
}

// ======================= меню =======================
void ConsoleUI::employeesMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- Сотрудники ---\n"
                  << "1. Список всех\n2. Найти по табельному номеру\n3. Найти по фамилии\n"
                  << "4. Фильтр по подразделению\n5. Фильтр по должности\n"
                  << "6. Сортировка по фамилии\n7. Сортировка по должности\n"
                  << "8. Сортировка по стажу\n0. Назад\n";
        int c = readInt("Выбор: ");
        try {
            switch (c) {
                case 1: printEmployees(db_, db_.getEmployees()); break;
                case 2: {
                    int tab = readInt("Табельный номер: ");
                    db_.findByTabNumber(tab)->print(std::cout);  // полиморфный вызов
                    break;
                }
                case 3:
                    printEmployees(db_, db_.findByLastName(readString("Фамилия: ")));
                    break;
                case 4:
                    printDepartments(db_);
                    printEmployees(db_, db_.filterByDepartment(readInt("id подразделения: ")));
                    break;
                case 5:
                    printPositions(db_);
                    printEmployees(db_, db_.filterByPosition(readInt("id должности: ")));
                    break;
                case 6: db_.sortByLastName(); printEmployees(db_, db_.getEmployees()); break;
                case 7: db_.sortByPosition(); printEmployees(db_, db_.getEmployees()); break;
                case 8:
                    db_.sortByExperience(Date::today());
                    printEmployees(db_, db_.getEmployees());
                    break;
                case 0: back = true; break;
                default: std::cout << "Нет такого пункта меню.\n";
            }
        } catch (const HrException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

void ConsoleUI::referencesMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- Справочники ---\n"
                  << "1. Показать подразделения\n2. Показать должности\n"
                  << "3. Добавить подразделение\n4. Удалить подразделение\n"
                  << "5. Добавить должность\n6. Удалить должность\n0. Назад\n";
        int c = readInt("Выбор: ");
        try {
            switch (c) {
                case 1: printDepartments(db_); break;
                case 2: printPositions(db_); break;
                case 3: {
                    int id = readInt("id подразделения: ");
                    std::string name = readString("Наименование: ");
                    int head = readInt("Табельный номер руководителя (0 - не назначен): ");
                    if (head != 0) db_.findByTabNumber(head);  // проверка, что сотрудник есть
                    std::string phone = readString("Телефон: ");
                    db_.addDepartment(Department(id, name, head, phone));
                    std::cout << "Подразделение добавлено.\n";
                    break;
                }
                case 4:
                    db_.removeDepartment(readInt("id подразделения: "));
                    std::cout << "Подразделение удалено.\n";
                    break;
                case 5: {
                    int id = readInt("id должности: ");
                    std::string title = readString("Наименование: ");
                    db_.addPosition(Position(id, title));
                    std::cout << "Должность добавлена.\n";
                    break;
                }
                case 6:
                    db_.removePosition(readInt("id должности: "));
                    std::cout << "Должность удалена.\n";
                    break;
                case 0: back = true; break;
                default: std::cout << "Нет такого пункта меню.\n";
            }
        } catch (const HrException& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

void ConsoleUI::ordersMenu() {
    bool back = false;
    while (!back) {
        std::cout << "\n--- Журнал приказов ---\n"
                  << "1. По порядку оформления\n2. От новых к старым (по дате)\n0. Назад\n";
        int c = readInt("Выбор: ");
        if (c == 0) { back = true; continue; }
        if (c != 1 && c != 2) { std::cout << "Нет такого пункта меню.\n"; continue; }

        if (db_.getOrders().empty()) {
            std::cout << "Журнал пуст.\n";
            continue;
        }
        List<std::shared_ptr<Order>> orders = db_.getOrders();  // копия списка
        if (c == 2) {
            // сортировка слиянием из List.h: новые приказы раньше
            orders.sort([](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
                if (b->getDate() < a->getDate()) return true;
                if (a->getDate() < b->getDate()) return false;
                return a->getNumber() > b->getNumber();
            });
        }
        for (const auto& o : orders)  // обход с помощью итератора списка
            std::cout << "[" << o->getType() << "] " << o->describe() << "\n";
        std::cout << "Всего приказов: " << orders.size() << "\n";
    }
}

void ConsoleUI::reportsMenu() {
    std::cout << "\n--- Отчёты ---\n"
              << "1. Штатный состав по подразделениям\n2. Штатный состав по должностям\n"
              << "3. Трудовой стаж сотрудников на дату\n0. Назад\n";
    int c = readInt("Выбор: ");
    if (c == 0) return;
    if (c < 1 || c > 3) {
        std::cout << "Нет такого пункта меню.\n";
        return;
    }
    Date onDate;
    if (c == 3) onDate = readDate("Дата (ДД.ММ.ГГГГ): ");
    int dest = readInt("Вывод: 1 - на экран, 2 - в файл: ");

    auto build = [&](std::ostream& os) {
        if (c == 1) ReportGenerator::staffByDepartment(db_, os);
        else if (c == 2) ReportGenerator::staffByPosition(db_, os);
        else ReportGenerator::experienceReport(db_, onDate, os);
    };

    if (dest == 2) {
        const char* names[] = {"staff_by_department.txt", "staff_by_position.txt", "experience.txt"};
        makeDir(dataDir_);
        makeDir(dataDir_ + "/reports");
        std::string path = dataDir_ + "/reports/" + names[c - 1];
        std::ofstream out(path);
        if (!out) throw FileException("Не удалось создать файл " + path);
        build(out);
        out.close();
        std::cout << "Отчёт сохранён: " << path << "\n";
    } else {
        std::cout << "\n";
        build(std::cout);
    }
}

// ======================= действия =======================
void ConsoleUI::hireEmployee() {
    std::cout << "\n--- Приём на работу ---\n";
    int tab = readInt("Табельный номер: ");
    std::string last = readString("Фамилия: ");
    std::string first = readString("Имя: ");
    std::string pat = readString("Отчество ('-', если нет): ");
    if (pat == "-") pat = "";
    Date birth = readDate("Дата рождения (ДД.ММ.ГГГГ): ");
    printDepartments(db_);
    int dep = readInt("id подразделения: ");
    printPositions(db_);
    int pos = readInt("id должности: ");
    Date hire = readDate("Дата приёма (ДД.ММ.ГГГГ): ");
    int isManager = readInt("Назначить руководителем этого подразделения? (1 - да, 0 - нет): ");

    std::shared_ptr<Employee> emp = std::make_shared<Employee>(tab, last, first, pat, birth, pos, dep, hire);
    if (isManager == 1) emp = std::make_shared<Manager>(*emp, dep);

    int number = db_.takeOrderNumber();
    runCommand(std::make_unique<ApplyOrderCommand>(db_, std::make_shared<HireOrder>(number, hire, emp)));
}

void ConsoleUI::transferEmployee() {
    std::cout << "\n--- Перевод сотрудника ---\n";
    int tab = readInt("Табельный номер: ");
    db_.findByTabNumber(tab);  // сразу проверяем, что сотрудник существует
    printDepartments(db_);
    int dep = readInt("id нового подразделения: ");
    printPositions(db_);
    int pos = readInt("id новой должности: ");
    Date date = readDate("Дата приказа (ДД.ММ.ГГГГ): ");

    int number = db_.takeOrderNumber();
    runCommand(std::make_unique<ApplyOrderCommand>(
        db_, std::make_shared<TransferOrder>(number, date, tab, pos, dep)));
}

void ConsoleUI::dismissEmployee() {
    std::cout << "\n--- Увольнение сотрудника ---\n";
    int tab = readInt("Табельный номер: ");
    db_.findByTabNumber(tab);
    Date date = readDate("Дата увольнения (ДД.ММ.ГГГГ): ");
    std::string reason = readString("Основание: ");

    int number = db_.takeOrderNumber();
    runCommand(std::make_unique<ApplyOrderCommand>(
        db_, std::make_shared<DismissalOrder>(number, date, tab, reason)));
}

void ConsoleUI::editEmployee() {
    std::cout << "\n--- Редактирование сотрудника ---\n";
    int tab = readInt("Табельный номер: ");
    std::shared_ptr<Employee> current = db_.findByTabNumber(tab);
    std::cout << "Пустой ввод - оставить без изменений.\n";

    std::shared_ptr<Employee> updated = current->clone();  // правим копию, не оригинал

    std::string last = readLineRaw("Фамилия [" + current->getLastName() + "]: ");
    std::string first = readLineRaw("Имя [" + current->getFirstName() + "]: ");
    std::string pat = readLineRaw("Отчество [" + current->getPatronymic() + "] ('-' - убрать): ");
    updated->setName(last.empty() ? current->getLastName() : last,
                     first.empty() ? current->getFirstName() : first,
                     pat.empty() ? current->getPatronymic() : (pat == "-" ? "" : pat));

    std::string birth = readLineRaw("Дата рождения [" + current->getBirthDate().toString() + "]: ");
    if (!birth.empty()) updated->setBirthDate(Date::parse(birth));

    printPositions(db_);
    std::string pos = readLineRaw("id должности [" + std::to_string(current->getPositionId()) + "]: ");
    if (!pos.empty()) updated->setPositionId(parseInt(pos));

    printDepartments(db_);
    std::string dep = readLineRaw("id подразделения [" + std::to_string(current->getDepartmentId()) + "]: ");
    if (!dep.empty()) updated->setDepartmentId(parseInt(dep));

    runCommand(std::make_unique<EditEmployeeCommand>(db_, updated));
}

void ConsoleUI::deleteEmployee() {
    std::cout << "\n--- Удаление сотрудника ---\n";
    int tab = readInt("Табельный номер: ");
    db_.findByTabNumber(tab)->print(std::cout);
    if (readInt("Удалить? (1 - да, 0 - нет): ") != 1) {
        std::cout << "Отменено.\n";
        return;
    }
    runCommand(std::make_unique<DeleteEmployeeCommand>(db_, tab));
}

void ConsoleUI::undoLastAction() {
    std::string text = commands_.lastDescription();  // запомнить до отмены
    commands_.undo();                                // NotFoundException, если стек пуст
    FileStorage::appendJournal(dataDir_, "Отмена: " + text);
    std::cout << "Отменено: " << text << "\n";
}
