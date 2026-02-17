#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include "Tariff.h"
#include "Ticket.h"
#include "Validation.h"

class Airport {
private:
    static Airport* instance;
    std::vector<Tariff*> tariffs;
    std::vector<Ticket*> tickets;

    Airport() = default;
    ~Airport();

public:
    static Airport* getInstance();
    static void destroyInstance();

    void addTariff(const std::string& dest, ServiceClass sClass, double price);
    void updateTariff(size_t index, const std::string& dest, ServiceClass sClass, double price);
    void removeTariff(size_t index);
    void removeTicket(size_t index);
    void buyTicket(const std::string& dest, ServiceClass sClass,
        const std::string& name, const std::string& passport);

    bool isPassportExists(const std::string& passport) const;
    std::string getPassengerNameByPassport(const std::string& passport) const;
    double getPassengerTotal(const std::string& passport) const;
    double getAllTicketsTotal() const;

    size_t getTariffsCount() const { return tariffs.size(); }
    size_t getTicketsCount() const { return tickets.size(); }
    size_t getUniquePassengersCount() const;

    std::vector<Tariff*> getTariffs() const { return tariffs; }
    std::vector<Ticket*> getTickets() const { return tickets; }

    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
};