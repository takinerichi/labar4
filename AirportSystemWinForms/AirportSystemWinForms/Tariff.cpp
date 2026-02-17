#include "Tariff.h"

Tariff::Tariff(const std::string& dest, ServiceClass sClass, double p)
    : destination(dest), serviceClass(sClass), price(p) {
}