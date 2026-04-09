#include "parking_lot.hpp"

#include <ctime>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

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
