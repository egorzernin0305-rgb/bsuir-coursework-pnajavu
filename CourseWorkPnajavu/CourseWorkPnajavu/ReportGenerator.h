#pragma once
#include <iosfwd>
#include "Date.h"
#include "PersonnelDatabase.h"

// Формирование отчётов. Все методы статические; вывод идёт в любой поток
// (std::cout для экрана или ofstream для файла в каталоге reports).
class ReportGenerator {
public:
    // Штатный состав по подразделениям: список сотрудников и их количество.
    static void staffByDepartment(const PersonnelDatabase& db, std::ostream& os);

    // Штатный состав по должностям.
    static void staffByPosition(const PersonnelDatabase& db, std::ostream& os);

    // Трудовой стаж всех сотрудников на дату onDate.
    static void experienceReport(const PersonnelDatabase& db, const Date& onDate,
                                 std::ostream& os);
};
