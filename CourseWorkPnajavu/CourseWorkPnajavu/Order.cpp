#include "Order.h"
#include "Exceptions.h"

Order::Order(int number, const Date& date, int tabNumber)
    : number_(number), date_(date), tabNumber_(tabNumber) {
    if (number <= 0) throw ValidationException("Номер приказа должен быть положительным");
    if (date.isEmpty()) throw ValidationException("Не указана дата приказа");
    if (tabNumber <= 0) throw ValidationException("Некорректный табельный номер в приказе");
}

int Order::getNumber() const { return number_; }
const Date& Order::getDate() const { return date_; }
int Order::getTabNumber() const { return tabNumber_; }
