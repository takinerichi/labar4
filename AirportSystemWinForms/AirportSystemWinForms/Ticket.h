#pragma once
#include <string>
#include "Tariff.h"

class Ticket {
public:
    Tariff* tariff;
    std::string passengerName;
    std::string passportData;

    Ticket(Tariff* t, const std::string& name, const std::string& passport);
    double getPrice() const;
};