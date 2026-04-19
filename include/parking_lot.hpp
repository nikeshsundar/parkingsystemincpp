#ifndef PARKING_LOT_HPP
#define PARKING_LOT_HPP

#include "models.hpp"

#include <string>
#include <unordered_map>
#include <vector>

class ParkingLot {
public:
    ParkingLot(int bikeSlots, int carSlots);

    bool checkInVehicle(
        const std::string& registrationNumber,
        VehicleType type,
        std::string& ticketIdOut,
        std::string& messageOut
    );

    bool checkOutVehicle(
        const std::string& ticketId,
        ParkingRecord& recordOut,
        std::string& messageOut
    );

    void displayAvailableSlots() const;
    void displayActiveTickets() const;
    void displaySummary() const;

    void updateRate(VehicleType type, double newRate);
    double getRate(VehicleType type) const;

    void loadData();
    void saveData() const;

private:
    std::vector<ParkingSlot> slots_;
    std::unordered_map<std::string, Ticket> activeTicketsById_;
    std::unordered_map<std::string, std::string> activeTicketByVehicle_;
    std::vector<ParkingRecord> history_;

    double ratesPerHour_[2] = {20.0, 40.0};
    int ticketCounter_ = 1;

    std::string activeTicketsFile_ = "active_tickets.csv";
    std::string historyFile_ = "parking_history.csv";

    ParkingSlot* findAvailableSlot(VehicleType type);
    ParkingSlot* findSlotById(int slotId);

    std::string generateTicketId();
    static std::string normalizeRegistration(const std::string& registration);
    static int calculateParkedMinutes(std::time_t entryTime, std::time_t exitTime);
    static double calculateFee(int parkedMinutes, double ratePerHour);
    static std::string formatTime(std::time_t timeValue);

    void updateCounterFromTicket(const std::string& ticketId);
    void loadActiveTickets();
    void loadHistory();
    void saveActiveTickets() const;
    void saveHistory() const;
};

#endif
