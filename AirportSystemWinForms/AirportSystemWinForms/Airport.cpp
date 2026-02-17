#include "Airport.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

Airport* Airport::instance = nullptr;

Airport* Airport::getInstance() {
    if (instance == nullptr) {
        instance = new Airport();
    }
    return instance;
}

void Airport::destroyInstance() {
    delete instance;
    instance = nullptr;
}

Airport::~Airport() {
    for (auto tariff : tariffs) delete tariff;
    for (auto ticket : tickets) delete ticket;
}

void Airport::addTariff(const std::string& dest, ServiceClass sClass, double price) {
    if (!isValidPrice(price)) {
        return;
    }

    for (auto tariff : tariffs) {
        if (tariff->destination == dest && tariff->serviceClass == sClass) {
            return;
        }
    }
    tariffs.push_back(new Tariff(dest, sClass, price));
}

void Airport::updateTariff(size_t index, const std::string& dest, ServiceClass sClass, double price) {
    if (index >= tariffs.size() || !isValidPrice(price)) return;
    Tariff* t = tariffs[index];
    t->destination = dest;
    t->serviceClass = sClass;
    t->price = price;
}

void Airport::removeTariff(size_t index) {
    if (index >= tariffs.size()) return;
    Tariff* toRemove = tariffs[index];
    for (auto it = tickets.begin(); it != tickets.end(); ) {
        if ((*it)->tariff == toRemove) {
            delete *it;
            it = tickets.erase(it);
        } else {
            ++it;
        }
    }
    delete toRemove;
    tariffs.erase(tariffs.begin() + index);
}

void Airport::removeTicket(size_t index) {
    if (index >= tickets.size()) return;
    delete tickets[index];
    tickets.erase(tickets.begin() + index);
}

void Airport::buyTicket(const std::string& dest, ServiceClass sClass,
    const std::string& name, const std::string& passport) {
    if (name.empty() || passport.empty() || dest.empty()) {
        return;
    }

    if (!isValidPassport(passport) || !isValidName(name)) {
        return;
    }

    if (isPassportExists(passport) && getPassengerNameByPassport(passport) != name) {
        return;
    }

    Tariff* selectedTariff = nullptr;
    for (auto tariff : tariffs) {
        if (tariff->destination == dest && tariff->serviceClass == sClass) {
            selectedTariff = tariff;
            break;
        }
    }

    if (selectedTariff != nullptr) {
        tickets.push_back(new Ticket(selectedTariff, name, passport));
    }
}

bool Airport::isPassportExists(const std::string& passport) const {
    for (auto ticket : tickets) {
        if (ticket->passportData == passport) {
            return true;
        }
    }
    return false;
}

std::string Airport::getPassengerNameByPassport(const std::string& passport) const {
    for (auto ticket : tickets) {
        if (ticket->passportData == passport) {
            return ticket->passengerName;
        }
    }
    return "";
}

double Airport::getPassengerTotal(const std::string& passport) const {
    double total = 0.0;
    for (auto ticket : tickets) {
        if (ticket->passportData == passport) {
            total += ticket->getPrice();
        }
    }
    return total;
}

double Airport::getAllTicketsTotal() const {
    double total = 0.0;
    for (auto ticket : tickets) {
        total += ticket->getPrice();
    }
    return total;
}

size_t Airport::getUniquePassengersCount() const {
    std::vector<std::string> uniquePassports;
    for (auto ticket : tickets) {
        if (std::find(uniquePassports.begin(), uniquePassports.end(), ticket->passportData) == uniquePassports.end()) {
            uniquePassports.push_back(ticket->passportData);
        }
    }
    return uniquePassports.size();
}

bool Airport::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << tariffs.size() << std::endl;
    for (auto tariff : tariffs) {
        file << tariff->destination << std::endl;
        file << static_cast<int>(tariff->serviceClass) << std::endl;
        file << tariff->price << std::endl;
    }

    file << tickets.size() << std::endl;
    for (auto ticket : tickets) {
        int tariffIndex = -1;
        for (size_t i = 0; i < tariffs.size(); i++) {
            if (tariffs[i] == ticket->tariff) {
                tariffIndex = static_cast<int>(i);
                break;
            }
        }
        file << tariffIndex << std::endl;
        file << ticket->passengerName << std::endl;
        file << ticket->passportData << std::endl;
    }

    file.close();
    return true;
}

bool Airport::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    for (auto tariff : tariffs) delete tariff;
    for (auto ticket : tickets) delete ticket;
    tariffs.clear();
    tickets.clear();

    size_t tariffsCount;
    file >> tariffsCount;
    file.ignore();

    for (size_t i = 0; i < tariffsCount; i++) {
        std::string destination;
        int sClassInt;
        double price;

        std::getline(file, destination);
        file >> sClassInt;
        file.ignore();
        file >> price;
        file.ignore();

        tariffs.push_back(new Tariff(destination, static_cast<ServiceClass>(sClassInt), price));
    }

    size_t ticketsCount;
    file >> ticketsCount;
    file.ignore();

    for (size_t i = 0; i < ticketsCount; i++) {
        int tariffIndex;
        std::string passengerName;
        std::string passportData;

        file >> tariffIndex;
        file.ignore();
        std::getline(file, passengerName);
        std::getline(file, passportData);

        if (tariffIndex >= 0 && tariffIndex < static_cast<int>(tariffs.size())) {
            tickets.push_back(new Ticket(tariffs[tariffIndex], passengerName, passportData));
        }
    }

    file.close();
    return true;
}