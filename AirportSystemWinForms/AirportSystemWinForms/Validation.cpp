#include "Validation.h"

bool isRussianLetter(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 192 && uc <= 255) || (uc >= 128 && uc <= 175);
}

bool isRussianUpper(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 192 && uc <= 223) || uc == 168;
}

bool isValidName(const std::string& name) {
    if (name.empty()) return false;
    if (!isRussianUpper(name[0])) return false;
    for (size_t i = 1; i < name.length(); i++) {
        if (!isRussianLetter(name[i])) return false;
    }
    return true;
}

bool isValidPassport(const std::string& passport) {
    if (passport.length() != 10) return false;
    for (char c : passport) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

bool isValidPrice(double price) {
    return price >= 0.01 && price <= 1000000.0;
}