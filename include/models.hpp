#ifndef MODELS_HPP
#define MODELS_HPP

#include <ctime>
#include <string>

enum class VehicleType {
    Bike = 0,
    Car = 1
};

struct Vehicle {
    std::string registrationNumber;
    VehicleType type;
};

struct ParkingSlot {
    int id{};
    VehicleType type{VehicleType::Car};
    bool occupied{false};
    std::string currentTicketId;
};

struct Ticket {
    std::string ticketId;
    Vehicle vehicle;
    int slotId{};
    std::time_t entryTime{};
};

struct ParkingRecord {
    Ticket ticket;
    std::time_t exitTime{};
    int parkedMinutes{};
    double fee{};
};

std::string vehicleTypeToString(VehicleType type);
bool tryParseVehicleType(const std::string& rawInput, VehicleType& typeOut);

#endif
