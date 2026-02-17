#pragma once
#include <string>

enum class ServiceClass {
    Economy,
    Business,
    First
};

// Функция возвращает std::string
std::string serviceClassToString(ServiceClass sClass);