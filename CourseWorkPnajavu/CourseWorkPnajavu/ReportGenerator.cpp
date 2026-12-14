#include "ReportGenerator.h"
#include <ostream>
#include <string>
#include "Exceptions.h"

namespace {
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
}  // namespace

void ReportGenerator::staffByDepartment(const PersonnelDatabase& db, std::ostream& os) {
    os << "ШТАТНЫЙ СОСТАВ ПО ПОДРАЗДЕЛЕНИЯМ\n";
    os << "================================\n";
    for (const auto& item : db.getDepartments()) {
        const Department& dep = item.second;
        os << "\nПодразделение: " << dep.getName() << " (id " << dep.getId() << ")";
        if (!dep.getPhone().empty()) os << ", тел. " << dep.getPhone();
        os << "\n";
        if (dep.getHeadTabNumber() != 0) {
            os << "Руководитель: ";
            try {
                os << db.findByTabNumber(dep.getHeadTabNumber())->getFullName();
            } catch (const NotFoundException&) {
                os << "таб. №" << dep.getHeadTabNumber() << " (не найден)";
            }
            os << "\n";
        }
        int count = 0;
        for (const auto& e : db.filterByDepartment(dep.getId())) {
            if (e->isDismissed()) continue;  // в штате только работающие
            ++count;
            os << "  " << count << ". " << e->getFullName() << " (таб. №" << e->getTabNumber()
               << "), " << positionTitle(db, e->getPositionId()) << "\n";
        }
        if (count == 0) os << "  сотрудников нет\n";
        os << "Всего: " << count << "\n";
    }
    if (db.getDepartments().empty()) os << "\nПодразделений нет.\n";
}

void ReportGenerator::staffByPosition(const PersonnelDatabase& db, std::ostream& os) {
    os << "ШТАТНЫЙ СОСТАВ ПО ДОЛЖНОСТЯМ\n";
    os << "============================\n";
    for (const auto& item : db.getPositions()) {
        const Position& pos = item.second;
        os << "\nДолжность: " << pos.getTitle() << " (id " << pos.getId() << ")\n";
        int count = 0;
        for (const auto& e : db.filterByPosition(pos.getId())) {
            if (e->isDismissed()) continue;
            ++count;
            os << "  " << count << ". " << e->getFullName() << " (таб. №" << e->getTabNumber()
               << "), " << departmentName(db, e->getDepartmentId()) << "\n";
        }
        if (count == 0) os << "  сотрудников нет\n";
        os << "Всего: " << count << "\n";
    }
    if (db.getPositions().empty()) os << "\nДолжностей нет.\n";
}

void ReportGenerator::experienceReport(const PersonnelDatabase& db, const Date& onDate,
                                       std::ostream& os) {
    os << "ТРУДОВОЙ СТАЖ СОТРУДНИКОВ НА " << onDate << "\n";
    os << "=================================\n";
    if (db.getEmployees().empty()) {
        os << "Сотрудников нет.\n";
        return;
    }
    for (const auto& e : db.getEmployees()) {
        os << "таб. №" << e->getTabNumber() << ", " << e->getFullName() << ", "
           << positionTitle(db, e->getPositionId()) << ", принят " << e->getHireDate();
        if (e->isDismissed()) os << ", уволен " << e->getDismissalDate();
        os << ": " << experienceText(e->calcExperience(onDate)) << "\n";
    }
}
