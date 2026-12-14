#include "FileStorage.h"
#include <cstdint>
#include <ctime>
#include <fstream>
#include <memory>
#include <sstream>
#include <vector>
#include "Exceptions.h"
#include "Manager.h"
#include "Orders.h"

#ifdef _WIN32
#include <direct.h>
static void makeDir(const std::string& path) { _mkdir(path.c_str()); }
#else
#include <sys/stat.h>
static void makeDir(const std::string& path) { mkdir(path.c_str(), 0755); }
#endif

namespace {

// ---------- низкоуровневые функции бинарного ввода-вывода ----------
// Формат: int - 4 байта (int32), дата - три int16 (день, месяц, год),
// строка - длина (uint32) и затем байты UTF-8.

void writeInt(std::ostream& out, int value) {
    std::int32_t v = value;
    out.write(reinterpret_cast<const char*>(&v), sizeof(v));
}

int readInt(std::istream& in) {
    std::int32_t v = 0;
    in.read(reinterpret_cast<char*>(&v), sizeof(v));
    if (!in) throw FileException("Неожиданный конец файла или ошибка чтения");
    return v;
}

void writeStr(std::ostream& out, const std::string& s) {
    std::uint32_t n = static_cast<std::uint32_t>(s.size());
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));
    out.write(s.data(), static_cast<std::streamsize>(s.size()));
}

std::string readStr(std::istream& in) {
    std::uint32_t n = 0;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    if (!in || n > 100000) throw FileException("Повреждена строка в файле");
    std::string s(n, '\0');
    if (n > 0) in.read(&s[0], n);
    if (!in) throw FileException("Неожиданный конец файла или ошибка чтения");
    return s;
}

void writeDate(std::ostream& out, const Date& d) {
    std::int16_t parts[3] = {d.getDay(), d.getMonth(), d.getYear()};
    out.write(reinterpret_cast<const char*>(parts), sizeof(parts));
}

Date readDate(std::istream& in) {
    std::int16_t parts[3] = {0, 0, 0};
    in.read(reinterpret_cast<char*>(parts), sizeof(parts));
    if (!in) throw FileException("Неожиданный конец файла или ошибка чтения");
    if (parts[0] == 0 && parts[1] == 0 && parts[2] == 0) return Date();  // пустая дата
    return Date(parts[0], parts[1], parts[2]);
}

// ---------- запись сотрудника (employees.dat и приказ о приеме в orders.dat) ----------
// Запись: роль (0 - сотрудник, 1 - руководитель), табельный номер, ФИО (3 строки),
// дата рождения, id должности, id подразделения, дата приема, признак увольнения,
// дата увольнения, [id подразделения руководителя - только для роли 1].
void writeEmployee(std::ostream& out, const Employee& e) {
    const Manager* m = dynamic_cast<const Manager*>(&e);
    writeInt(out, m ? 1 : 0);
    writeInt(out, e.getTabNumber());
    writeStr(out, e.getLastName());
    writeStr(out, e.getFirstName());
    writeStr(out, e.getPatronymic());
    writeDate(out, e.getBirthDate());
    writeInt(out, e.getPositionId());
    writeInt(out, e.getDepartmentId());
    writeDate(out, e.getHireDate());
    writeInt(out, e.isDismissed() ? 1 : 0);
    writeDate(out, e.getDismissalDate());
    if (m) writeInt(out, m->getManagedDepartmentId());
}

std::shared_ptr<Employee> readEmployee(std::istream& in) {
    int role = readInt(in);
    int tab = readInt(in);
    std::string last = readStr(in);
    std::string first = readStr(in);
    std::string pat = readStr(in);
    Date birth = readDate(in);
    int pos = readInt(in);
    int dep = readInt(in);
    Date hire = readDate(in);
    int dismissed = readInt(in);
    Date dismissalDate = readDate(in);

    Employee base(tab, last, first, pat, birth, pos, dep, hire);
    if (dismissed == 1) base.dismiss(dismissalDate);

    if (role == 1) return std::make_shared<Manager>(base, readInt(in));
    if (role != 0) throw FileException("Неизвестная роль сотрудника в файле");
    return std::make_shared<Employee>(base);
}

// ---------- текстовые файлы ----------
std::vector<std::string> split(const std::string& line, char sep) {
    std::vector<std::string> parts;
    std::string cur;
    std::istringstream ss(line);
    while (std::getline(ss, cur, sep)) parts.push_back(cur);
    if (!line.empty() && line.back() == sep) parts.push_back("");  // пустое последнее поле
    return parts;
}

// В текстовом файле нельзя хранить ';' и перевод строки - заменяем их пробелом.
std::string clean(std::string s) {
    for (char& c : s)
        if (c == ';' || c == '\n' || c == '\r') c = ' ';
    return s;
}

int toInt(const std::string& s, const std::string& path) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) throw std::invalid_argument("");
        return v;
    } catch (const std::exception&) {
        throw FileException("Повреждён файл " + path + ": ожидалось число, найдено '" + s + "'");
    }
}

}  // namespace

// ======================= публичные методы =======================
void FileStorage::load(PersonnelDatabase& db, const std::string& dir) {
    // Порядок важен: сначала справочники, потом сотрудники, потом приказы.
    loadDepartments(db, dir + "/departments.txt");
    loadPositions(db, dir + "/positions.txt");
    loadEmployees(db, dir + "/employees.dat");
    loadOrders(db, dir + "/orders.dat");
}

void FileStorage::save(const PersonnelDatabase& db, const std::string& dir) {
    makeDir(dir);
    saveDepartments(db, dir + "/departments.txt");
    savePositions(db, dir + "/positions.txt");
    saveEmployees(db, dir + "/employees.dat");
    saveOrders(db, dir + "/orders.dat");
}

void FileStorage::appendJournal(const std::string& dir, const std::string& text) {
    makeDir(dir);
    std::string path = dir + "/journal.log";
    std::ofstream out(path, std::ios::app);
    if (!out) throw FileException("Не удалось открыть файл " + path);

    std::time_t t = std::time(nullptr);
    std::tm lt;
    localtime_s(&lt, &t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &lt);
    out << buf << "; " << text << "\n";
    if (!out) throw FileException("Не удалось записать в файл " + path);
}

// ======================= текстовые файлы =======================
void FileStorage::loadDepartments(PersonnelDatabase& db, const std::string& path) {
    std::ifstream in(path);
    if (!in) return;  // первый запуск
    std::string line;
    try {
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            std::vector<std::string> f = split(line, ';');
            if (f.size() != 4) throw FileException("Повреждён файл " + path + ": неверное число полей");
            db.addDepartment(Department(toInt(f[0], path), f[1], toInt(f[2], path), f[3]));
        }
    } catch (const FileException&) {
        throw;
    } catch (const HrException& e) {
        throw FileException("Повреждён файл " + path + ": " + e.what());
    }
}

void FileStorage::saveDepartments(const PersonnelDatabase& db, const std::string& path) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) throw FileException("Не удалось открыть файл " + path + " для записи");
    for (const auto& item : db.getDepartments()) {
        const Department& d = item.second;
        out << d.getId() << ';' << clean(d.getName()) << ';' << d.getHeadTabNumber() << ';'
            << clean(d.getPhone()) << '\n';
    }
    if (!out) throw FileException("Ошибка записи в файл " + path);
}

void FileStorage::loadPositions(PersonnelDatabase& db, const std::string& path) {
    std::ifstream in(path);
    if (!in) return;
    std::string line;
    try {
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;
            std::vector<std::string> f = split(line, ';');
            if (f.size() != 2) throw FileException("Повреждён файл " + path + ": неверное число полей");
            db.addPosition(Position(toInt(f[0], path), f[1]));
        }
    } catch (const FileException&) {
        throw;
    } catch (const HrException& e) {
        throw FileException("Повреждён файл " + path + ": " + e.what());
    }
}

void FileStorage::savePositions(const PersonnelDatabase& db, const std::string& path) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) throw FileException("Не удалось открыть файл " + path + " для записи");
    for (const auto& item : db.getPositions()) {
        const Position& p = item.second;
        out << p.getId() << ';' << clean(p.getTitle()) << '\n';
    }
    if (!out) throw FileException("Ошибка записи в файл " + path);
}

// ======================= бинарные файлы =======================
// employees.dat: количество записей (int), затем записи сотрудников (см. writeEmployee).
void FileStorage::loadEmployees(PersonnelDatabase& db, const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return;
    try {
        int count = readInt(in);
        if (count < 0) throw FileException("Повреждён файл " + path);
        for (int i = 0; i < count; ++i) db.addEmployee(readEmployee(in));
    } catch (const FileException& e) {
        throw FileException(std::string(e.what()) + " (" + path + ")");
    } catch (const HrException& e) {
        throw FileException("Повреждён файл " + path + ": " + e.what());
    }
}

void FileStorage::saveEmployees(const PersonnelDatabase& db, const std::string& path) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) throw FileException("Не удалось открыть файл " + path + " для записи");
    writeInt(out, static_cast<int>(db.getEmployees().size()));
    for (const auto& e : db.getEmployees()) writeEmployee(out, *e);
    if (!out) throw FileException("Ошибка записи в файл " + path);
}

// orders.dat: количество приказов (int), затем для каждого:
// вид (1 - прием, 2 - перевод, 3 - увольнение), номер, дата, табельный номер, и
//   прием: запись сотрудника; перевод: id новой должности, id нового подразделения;
//   увольнение: основание (строка).
void FileStorage::loadOrders(PersonnelDatabase& db, const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return;
    try {
        int count = readInt(in);
        if (count < 0) throw FileException("Повреждён файл " + path);
        for (int i = 0; i < count; ++i) {
            int type = readInt(in);
            int number = readInt(in);
            Date date = readDate(in);
            int tab = readInt(in);
            std::shared_ptr<Order> order;
            if (type == 1) {
                order = std::make_shared<HireOrder>(number, date, readEmployee(in));
            } else if (type == 2) {
                int pos = readInt(in);
                int dep = readInt(in);
                order = std::make_shared<TransferOrder>(number, date, tab, pos, dep);
            } else if (type == 3) {
                order = std::make_shared<DismissalOrder>(number, date, tab, readStr(in));
            } else {
                throw FileException("Неизвестный вид приказа в файле");
            }
            db.addOrder(order);  // только в журнал: изменения уже есть в employees.dat
        }
    } catch (const FileException& e) {
        throw FileException(std::string(e.what()) + " (" + path + ")");
    } catch (const HrException& e) {
        throw FileException("Повреждён файл " + path + ": " + e.what());
    }
}

void FileStorage::saveOrders(const PersonnelDatabase& db, const std::string& path) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) throw FileException("Не удалось открыть файл " + path + " для записи");
    writeInt(out, static_cast<int>(db.getOrders().size()));
    for (const auto& o : db.getOrders()) {
        int type = 0;
        if (dynamic_cast<const HireOrder*>(o.get())) type = 1;
        else if (dynamic_cast<const TransferOrder*>(o.get())) type = 2;
        else if (dynamic_cast<const DismissalOrder*>(o.get())) type = 3;
        writeInt(out, type);
        writeInt(out, o->getNumber());
        writeDate(out, o->getDate());
        writeInt(out, o->getTabNumber());
        if (type == 1) {
            writeEmployee(out, *static_cast<const HireOrder*>(o.get())->getEmployee());
        } else if (type == 2) {
            const TransferOrder* t = static_cast<const TransferOrder*>(o.get());
            writeInt(out, t->getNewPositionId());
            writeInt(out, t->getNewDepartmentId());
        } else if (type == 3) {
            writeStr(out, static_cast<const DismissalOrder*>(o.get())->getReason());
        }
    }
    if (!out) throw FileException("Ошибка записи в файл " + path);
}
