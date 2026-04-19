#include "parking_lot.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int readIntInRange(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);

        std::stringstream stream(line);
        int value = 0;
        char trailing = '\0';
        if ((stream >> value) && !(stream >> trailing) && value >= minValue && value <= maxValue) {
            return value;
        }

        std::cout << "Invalid input. Please enter a number between "
                  << minValue << " and " << maxValue << ".\n";
    }
}

double readPositiveDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);

        std::stringstream stream(line);
        double value = 0.0;
        char trailing = '\0';
        if ((stream >> value) && !(stream >> trailing) && value > 0.0) {
            return value;
        }

        std::cout << "Invalid input. Please enter a positive number.\n";
    }
}

std::string formatLocalTime(std::time_t timeValue) {
    if (timeValue <= 0) {
        return "-";
    }

    std::tm localTime{};
#ifdef _MSC_VER
    if (localtime_s(&localTime, &timeValue) != 0) {
        return "-";
    }
#else
    std::tm* timePtr = std::localtime(&timeValue);
    if (timePtr == nullptr) {
        return "-";
    }
    localTime = *timePtr;
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}

VehicleType chooseVehicleType() {
    std::cout << "\nVehicle Type\n";
    std::cout << "1. Bike\n";
    std::cout << "2. Car\n";

    const int choice = readIntInRange("Choose type: ", 1, 2);
    if (choice == 1) {
        return VehicleType::Bike;
    }
    return VehicleType::Car;
}

void showMenu() {
    std::cout << "\n========== Parking Lot Menu ==========";
    std::cout << "\n1. Check-in vehicle";
    std::cout << "\n2. Generate bill (check-out)";
    std::cout << "\n3. Show slot availability";
    std::cout << "\n4. Show active tickets";
    std::cout << "\n5. Show summary report";
    std::cout << "\n6. Update hourly rate";
    std::cout << "\n7. Exit";
    std::cout << "\n======================================\n";
}

int main() {
    std::cout << "===== Parking Lot Management System =====\n";
    const int bikeSlots = readIntInRange("Enter number of bike slots: ", 0, 1000000);
    const int carSlots = readIntInRange("Enter number of car slots: ", 0, 1000000);

    ParkingLot parkingLot(bikeSlots, carSlots);
    parkingLot.loadData();
    std::cout << "Saved records loaded.\n";

    bool running = true;
    while (running) {
        showMenu();
        const int choice = readIntInRange("Select option: ", 1, 7);

        if (choice == 1) {
            std::cout << "Enter vehicle registration number: ";
            std::string registrationNumber;
            std::getline(std::cin, registrationNumber);
            const VehicleType type = chooseVehicleType();

            std::string ticketId;
            std::string message;
            if (parkingLot.checkInVehicle(registrationNumber, type, ticketId, message)) {
                std::cout << message << "\n";
                std::cout << "Generated ticket: " << ticketId << "\n";
            } else {
                std::cout << "Check-in failed: " << message << "\n";
            }
        } else if (choice == 2) {
            std::cout << "Enter ticket ID: ";
            std::string ticketId;
            std::getline(std::cin, ticketId);

            ParkingRecord record;
            std::string message;
            if (parkingLot.checkOutVehicle(ticketId, record, message)) {
                const double hourlyRate = parkingLot.getRate(record.ticket.vehicle.type);
                const double parkedHours = static_cast<double>(record.parkedMinutes) / 60.0;
                const int billedHours = static_cast<int>(std::ceil(parkedHours));

                std::cout << message << "\n";
                std::cout << "\n========== PARKING BILL ==========" << "\n";
                std::cout << "Ticket ID       : " << record.ticket.ticketId << "\n";
                std::cout << "Vehicle         : " << record.ticket.vehicle.registrationNumber << "\n";
                std::cout << "Type            : " << vehicleTypeToString(record.ticket.vehicle.type) << "\n";
                std::cout << "Slot            : " << record.ticket.slotId << "\n";
                std::cout << "Check-in Time   : " << formatLocalTime(record.ticket.entryTime) << "\n";
                std::cout << "Check-out Time  : " << formatLocalTime(record.exitTime) << "\n";
                std::cout << "Duration (min)  : " << record.parkedMinutes << "\n";
                std::cout << std::fixed << std::setprecision(2);
                std::cout << "Duration (hour) : " << parkedHours << "\n";
                std::cout << "Billed Hours    : " << billedHours << "\n";
                std::cout << "Rate / Hour     : " << hourlyRate << "\n";
                std::cout << "Total Charge    : " << record.fee << "\n";
                std::cout << "==================================" << "\n";
            } else {
                std::cout << "Check-out failed: " << message << "\n";
            }
        } else if (choice == 3) {
            parkingLot.displayAvailableSlots();
        } else if (choice == 4) {
            parkingLot.displayActiveTickets();
        } else if (choice == 5) {
            parkingLot.displaySummary();
        } else if (choice == 6) {
            const VehicleType type = chooseVehicleType();
            const double newRate = readPositiveDouble("Enter new hourly rate: ");
            parkingLot.updateRate(type, newRate);
            std::cout << "Updated " << vehicleTypeToString(type)
                      << " rate to " << std::fixed << std::setprecision(2) << newRate << "\n";
        } else {
            parkingLot.saveData();
            std::cout << "Data saved. Exiting application.\n";
            running = false;
        }
    }

    return 0;
}

namespace {

int toIndex(VehicleType type) {
    return static_cast<int>(type);
}

std::string trim(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }

    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }

    return input.substr(start, end - start);
}

std::string toUpper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    return value;
}

std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string token;

    while (std::getline(stream, token, ',')) {
        parts.push_back(trim(token));
    }

    return parts;
}

} // namespace

std::string vehicleTypeToString(VehicleType type) {
    switch (type) {
    case VehicleType::Bike:
        return "BIKE";
    case VehicleType::Car:
        return "CAR";
    default:
        return "UNKNOWN";
    }
}

bool tryParseVehicleType(const std::string& rawInput, VehicleType& typeOut) {
    const std::string normalized = toUpper(trim(rawInput));

    if (normalized == "1" || normalized == "BIKE") {
        typeOut = VehicleType::Bike;
        return true;
    }

    if (normalized == "2" || normalized == "CAR") {
        typeOut = VehicleType::Car;
        return true;
    }

    return false;
}

ParkingLot::ParkingLot(int bikeSlots, int carSlots) {
    int nextId = 1;

    for (int i = 0; i < std::max(0, bikeSlots); ++i) {
        slots_.push_back({nextId++, VehicleType::Bike, false, ""});
    }

    for (int i = 0; i < std::max(0, carSlots); ++i) {
        slots_.push_back({nextId++, VehicleType::Car, false, ""});
    }
}

bool ParkingLot::checkInVehicle(
    const std::string& registrationNumber,
    VehicleType type,
    std::string& ticketIdOut,
    std::string& messageOut
) {
    const std::string normalizedRegistration = normalizeRegistration(registrationNumber);

    if (normalizedRegistration.empty()) {
        messageOut = "Registration number cannot be empty.";
        return false;
    }

    if (activeTicketByVehicle_.find(normalizedRegistration) != activeTicketByVehicle_.end()) {
        messageOut = "Vehicle is already parked in the lot.";
        return false;
    }

    ParkingSlot* slot = findAvailableSlot(type);
    if (slot == nullptr) {
        messageOut = "No available slot for " + vehicleTypeToString(type) + ".";
        return false;
    }

    const std::string ticketId = generateTicketId();
    Ticket ticket;
    ticket.ticketId = ticketId;
    ticket.vehicle = {normalizedRegistration, type};
    ticket.slotId = slot->id;
    ticket.entryTime = std::time(nullptr);

    slot->occupied = true;
    slot->currentTicketId = ticketId;

    activeTicketsById_[ticketId] = ticket;
    activeTicketByVehicle_[normalizedRegistration] = ticketId;

    ticketIdOut = ticketId;
    messageOut = "Vehicle parked successfully in slot " + std::to_string(slot->id)
        + ". Check-in time: " + formatTime(ticket.entryTime) + ".";

    saveActiveTickets();
    return true;
}

bool ParkingLot::checkOutVehicle(
    const std::string& ticketId,
    ParkingRecord& recordOut,
    std::string& messageOut
) {
    const std::string normalizedTicketId = trim(ticketId);
    auto ticketIt = activeTicketsById_.find(normalizedTicketId);

    if (ticketIt == activeTicketsById_.end()) {
        messageOut = "Ticket not found.";
        return false;
    }

    const Ticket ticket = ticketIt->second;
    const std::time_t exitTime = std::time(nullptr);
    const int parkedMinutes = calculateParkedMinutes(ticket.entryTime, exitTime);
    const double fee = calculateFee(parkedMinutes, getRate(ticket.vehicle.type));

    ParkingRecord record;
    record.ticket = ticket;
    record.exitTime = exitTime;
    record.parkedMinutes = parkedMinutes;
    record.fee = fee;

    history_.push_back(record);

    ParkingSlot* slot = findSlotById(ticket.slotId);
    if (slot != nullptr) {
        slot->occupied = false;
        slot->currentTicketId.clear();
    }

    activeTicketByVehicle_.erase(ticket.vehicle.registrationNumber);
    activeTicketsById_.erase(ticketIt);

    recordOut = record;
    messageOut = "Checkout completed.";

    saveActiveTickets();
    saveHistory();
    return true;
}

void ParkingLot::displayAvailableSlots() const {
    struct SlotStats {
        int total = 0;
        int available = 0;
    };

    SlotStats stats[2];

    for (const ParkingSlot& slot : slots_) {
        SlotStats& current = stats[toIndex(slot.type)];
        ++current.total;
        if (!slot.occupied) {
            ++current.available;
        }
    }

    std::cout << "\nSlot Availability\n";
    std::cout << std::left << std::setw(10) << "Type"
              << std::setw(12) << "Total"
              << std::setw(12) << "Available"
              << "Occupied\n";

    for (VehicleType type : {VehicleType::Bike, VehicleType::Car}) {
        const SlotStats& current = stats[toIndex(type)];
        std::cout << std::left << std::setw(10) << vehicleTypeToString(type)
                  << std::setw(12) << current.total
                  << std::setw(12) << current.available
                  << (current.total - current.available) << "\n";
    }
}

void ParkingLot::displayActiveTickets() const {
    std::cout << "\nActive Tickets\n";
    if (activeTicketsById_.empty()) {
        std::cout << "No active vehicles in the lot.\n";
        return;
    }

    std::vector<std::string> ticketIds;
    ticketIds.reserve(activeTicketsById_.size());
    for (const auto& entry : activeTicketsById_) {
        ticketIds.push_back(entry.first);
    }
    std::sort(ticketIds.begin(), ticketIds.end());

    std::cout << std::left << std::setw(10) << "Ticket"
              << std::setw(15) << "Vehicle"
              << std::setw(8) << "Type"
              << std::setw(8) << "Slot"
              << "Entry Time\n";

    for (const std::string& ticketId : ticketIds) {
        const Ticket& ticket = activeTicketsById_.at(ticketId);
        std::cout << std::left << std::setw(10) << ticket.ticketId
                  << std::setw(15) << ticket.vehicle.registrationNumber
                  << std::setw(8) << vehicleTypeToString(ticket.vehicle.type)
                  << std::setw(8) << ticket.slotId
                  << formatTime(ticket.entryTime) << "\n";
    }
}

void ParkingLot::displaySummary() const {
    const int totalSlots = static_cast<int>(slots_.size());
    const int occupiedSlots = static_cast<int>(activeTicketsById_.size());
    const int completedTickets = static_cast<int>(history_.size());

    double totalRevenue = 0.0;
    for (const ParkingRecord& record : history_) {
        totalRevenue += record.fee;
    }

    const double occupancyPercent = totalSlots > 0
        ? (static_cast<double>(occupiedSlots) * 100.0 / static_cast<double>(totalSlots))
        : 0.0;

    std::cout << "\nParking Lot Summary\n";
    std::cout << "Total slots        : " << totalSlots << "\n";
    std::cout << "Currently occupied : " << occupiedSlots << "\n";
    std::cout << "Completed tickets  : " << completedTickets << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Occupancy          : " << occupancyPercent << "%\n";
    std::cout << "Total revenue      : " << totalRevenue << "\n";
    std::cout << "Rates per hour     : BIKE=" << getRate(VehicleType::Bike)
              << ", CAR=" << getRate(VehicleType::Car) << "\n";
}

void ParkingLot::updateRate(VehicleType type, double newRate) {
    if (newRate > 0.0) {
        ratesPerHour_[toIndex(type)] = newRate;
    }
}

double ParkingLot::getRate(VehicleType type) const {
    return ratesPerHour_[toIndex(type)];
}

void ParkingLot::loadData() {
    activeTicketsById_.clear();
    activeTicketByVehicle_.clear();
    history_.clear();
    ticketCounter_ = 1;

    for (ParkingSlot& slot : slots_) {
        slot.occupied = false;
        slot.currentTicketId.clear();
    }

    loadActiveTickets();
    loadHistory();
}

void ParkingLot::saveData() const {
    saveActiveTickets();
    saveHistory();
}

ParkingSlot* ParkingLot::findAvailableSlot(VehicleType type) {
    for (ParkingSlot& slot : slots_) {
        if (!slot.occupied && slot.type == type) {
            return &slot;
        }
    }
    return nullptr;
}

ParkingSlot* ParkingLot::findSlotById(int slotId) {
    for (ParkingSlot& slot : slots_) {
        if (slot.id == slotId) {
            return &slot;
        }
    }
    return nullptr;
}

std::string ParkingLot::generateTicketId() {
    std::ostringstream stream;
    stream << "TCK" << std::setw(4) << std::setfill('0') << ticketCounter_++;
    return stream.str();
}

std::string ParkingLot::normalizeRegistration(const std::string& registration) {
    return toUpper(trim(registration));
}

int ParkingLot::calculateParkedMinutes(std::time_t entryTime, std::time_t exitTime) {
    const double seconds = std::difftime(exitTime, entryTime);
    if (seconds <= 0.0) {
        return 1;
    }

    return std::max(1, static_cast<int>(std::ceil(seconds / 60.0)));
}

double ParkingLot::calculateFee(int parkedMinutes, double ratePerHour) {
    const double parkedHours = static_cast<double>(parkedMinutes) / 60.0;
    return std::ceil(parkedHours) * ratePerHour;
}

std::string ParkingLot::formatTime(std::time_t timeValue) {
    if (timeValue <= 0) {
        return "-";
    }

    std::tm localTime{};
#ifdef _MSC_VER
    if (localtime_s(&localTime, &timeValue) != 0) {
        return "-";
    }
#else
    std::tm* timePtr = std::localtime(&timeValue);
    if (timePtr == nullptr) {
        return "-";
    }
    localTime = *timePtr;
#endif

    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}

void ParkingLot::updateCounterFromTicket(const std::string& ticketId) {
    if (ticketId.rfind("TCK", 0) != 0) {
        return;
    }

    const std::string numberPart = ticketId.substr(3);
    if (numberPart.empty()) {
        return;
    }

    if (!std::all_of(numberPart.begin(), numberPart.end(), [](unsigned char ch) {
            return std::isdigit(ch) != 0;
        })) {
        return;
    }

    const int ticketNumber = std::stoi(numberPart);
    if (ticketNumber >= ticketCounter_) {
        ticketCounter_ = ticketNumber + 1;
    }
}

void ParkingLot::loadActiveTickets() {
    std::ifstream input(activeTicketsFile_);
    if (!input.is_open()) {
        return;
    }

    std::string line;
    bool firstLine = true;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        if (firstLine && line.find("ticket_id") == 0) {
            firstLine = false;
            continue;
        }
        firstLine = false;

        const std::vector<std::string> parts = splitCsv(line);
        if (parts.size() != 5) {
            continue;
        }

        VehicleType type;
        if (!tryParseVehicleType(parts[2], type)) {
            continue;
        }

        int slotId = 0;
        long long entryEpoch = 0;
        try {
            slotId = std::stoi(parts[3]);
            entryEpoch = std::stoll(parts[4]);
        } catch (...) {
            continue;
        }

        ParkingSlot* slot = findSlotById(slotId);
        if (slot == nullptr || slot->occupied || slot->type != type) {
            continue;
        }

        const std::string registration = normalizeRegistration(parts[1]);
        if (registration.empty()) {
            continue;
        }

        Ticket ticket;
        ticket.ticketId = parts[0];
        ticket.vehicle = {registration, type};
        ticket.slotId = slotId;
        ticket.entryTime = static_cast<std::time_t>(entryEpoch);

        if (ticket.ticketId.empty() || activeTicketsById_.find(ticket.ticketId) != activeTicketsById_.end()) {
            continue;
        }

        if (activeTicketByVehicle_.find(ticket.vehicle.registrationNumber) != activeTicketByVehicle_.end()) {
            continue;
        }

        activeTicketsById_[ticket.ticketId] = ticket;
        activeTicketByVehicle_[ticket.vehicle.registrationNumber] = ticket.ticketId;

        slot->occupied = true;
        slot->currentTicketId = ticket.ticketId;

        updateCounterFromTicket(ticket.ticketId);
    }
}

void ParkingLot::loadHistory() {
    std::ifstream input(historyFile_);
    if (!input.is_open()) {
        return;
    }

    std::string line;
    bool firstLine = true;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        if (firstLine && line.find("ticket_id") == 0) {
            firstLine = false;
            continue;
        }
        firstLine = false;

        const std::vector<std::string> parts = splitCsv(line);
        if (parts.size() != 8) {
            continue;
        }

        VehicleType type;
        if (!tryParseVehicleType(parts[2], type)) {
            continue;
        }

        int slotId = 0;
        long long entryEpoch = 0;
        long long exitEpoch = 0;
        int parkedMinutes = 0;
        double fee = 0.0;
        try {
            slotId = std::stoi(parts[3]);
            entryEpoch = std::stoll(parts[4]);
            exitEpoch = std::stoll(parts[5]);
            parkedMinutes = std::stoi(parts[6]);
            fee = std::stod(parts[7]);
        } catch (...) {
            continue;
        }

        const std::string registration = normalizeRegistration(parts[1]);
        if (registration.empty()) {
            continue;
        }

        Ticket ticket;
        ticket.ticketId = parts[0];
        ticket.vehicle = {registration, type};
        ticket.slotId = slotId;
        ticket.entryTime = static_cast<std::time_t>(entryEpoch);

        ParkingRecord record;
        record.ticket = ticket;
        record.exitTime = static_cast<std::time_t>(exitEpoch);
        record.parkedMinutes = std::max(parkedMinutes, 1);
        record.fee = std::max(fee, 0.0);

        history_.push_back(record);
        updateCounterFromTicket(ticket.ticketId);
    }
}

void ParkingLot::saveActiveTickets() const {
    std::ofstream output(activeTicketsFile_, std::ios::trunc);
    if (!output.is_open()) {
        return;
    }

    output << "ticket_id,vehicle_number,vehicle_type,slot_id,entry_epoch\n";

    std::vector<std::string> ticketIds;
    ticketIds.reserve(activeTicketsById_.size());
    for (const auto& entry : activeTicketsById_) {
        ticketIds.push_back(entry.first);
    }
    std::sort(ticketIds.begin(), ticketIds.end());

    for (const std::string& ticketId : ticketIds) {
        const Ticket& ticket = activeTicketsById_.at(ticketId);
        output << ticket.ticketId << ","
               << ticket.vehicle.registrationNumber << ","
               << vehicleTypeToString(ticket.vehicle.type) << ","
               << ticket.slotId << ","
               << static_cast<long long>(ticket.entryTime) << "\n";
    }
}

void ParkingLot::saveHistory() const {
    std::ofstream output(historyFile_, std::ios::trunc);
    if (!output.is_open()) {
        return;
    }

    output << "ticket_id,vehicle_number,vehicle_type,slot_id,entry_epoch,exit_epoch,parked_minutes,fee\n";
    output << std::fixed << std::setprecision(2);

    for (const ParkingRecord& record : history_) {
        output << record.ticket.ticketId << ","
               << record.ticket.vehicle.registrationNumber << ","
               << vehicleTypeToString(record.ticket.vehicle.type) << ","
               << record.ticket.slotId << ","
               << static_cast<long long>(record.ticket.entryTime) << ","
               << static_cast<long long>(record.exitTime) << ","
               << record.parkedMinutes << ","
               << record.fee << "\n";
    }
}
