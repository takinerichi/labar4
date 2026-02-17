#pragma once
#include <string>
#include "ServiceClass.h"

class Tariff {
public:
    std::string destination;
    ServiceClass serviceClass;
    double price;

    Tariff(const std::string& dest, ServiceClass sClass, double p);
};