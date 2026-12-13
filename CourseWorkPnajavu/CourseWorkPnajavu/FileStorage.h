#pragma once
#include <string>
#include "PersonnelDatabase.h"

// Чтение и запись файлов данных. Все методы статические.
// При любой ошибке файла выбрасывается FileException.
class FileStorage {
public:
    // Загружает все файлы из каталога dir в базу:
    // departments.txt, positions.txt, employees.dat, orders.dat.
    // Если файла нет (первый запуск) - база остаётся пустой.
    static void load(PersonnelDatabase& db, const std::string& dir);

    // Сохраняет все данные базы в каталог dir.
    static void save(const PersonnelDatabase& db, const std::string& dir);

    // Дописывает в journal.log строку "ДД.ММ.ГГГГ ЧЧ:ММ:СС; text".
    static void appendJournal(const std::string& dir, const std::string& text);

private:
    // Текстовые файлы: поля разделены символом ';', одна запись - одна строка.
    static void loadDepartments(PersonnelDatabase& db, const std::string& path);
    static void saveDepartments(const PersonnelDatabase& db, const std::string& path);
    static void loadPositions(PersonnelDatabase& db, const std::string& path);
    static void savePositions(const PersonnelDatabase& db, const std::string& path);

    // Бинарные файлы: поля записываются последовательно (структура - таблица 2.2).
    static void loadEmployees(PersonnelDatabase& db, const std::string& path);
    static void saveEmployees(const PersonnelDatabase& db, const std::string& path);
    static void loadOrders(PersonnelDatabase& db, const std::string& path);
    static void saveOrders(const PersonnelDatabase& db, const std::string& path);
};
