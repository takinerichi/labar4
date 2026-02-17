#include "ServiceClass.h"
#include <string>

std::string serviceClassToString(ServiceClass sClass) {
    switch (sClass) {
    case ServiceClass::Economy:
        return "Эконом";
    case ServiceClass::Business:
        return "Бизнес";
    case ServiceClass::First:
        return "Первый";
    default:
        return "Неизвестно";
    }
}