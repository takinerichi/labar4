#include "Ticket.h"

Ticket::Ticket(Tariff* t, const std::string& name, const std::string& passport)
    : tariff(t), passengerName(name), passportData(passport) {
}

double Ticket::getPrice() const {
    return tariff->price;
}