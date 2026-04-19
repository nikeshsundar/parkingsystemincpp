# Parking Lot Management System (C++)

An intermediate-level C++ console project using object-oriented design, STL containers, input validation, and file persistence.

## Features

- Multi-type parking slots: Bike, Car
- Vehicle check-in with ticket generation
- Generate bill at checkout with automatic hour calculation and total charge
- Per-type hourly rate configuration
- Slot availability view
- Active ticket listing
- Summary report: occupancy, completed tickets, and revenue
- CSV persistence for active tickets and checkout history

## Project Structure

```
include/
  models.hpp
  parking_lot.hpp
src/
  main.cpp
  parking_lot.cpp
CMakeLists.txt
README.md
```

## Build and Run (g++)

From project root:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/parking_lot.cpp -o parking_lot
./parking_lot
```

On Windows (PowerShell):

```powershell
g++ -std=c++17 -Iinclude src/main.cpp src/parking_lot.cpp -o parking_lot.exe
.\parking_lot.exe
```

## Build and Run (CMake)

```bash
cmake -S . -B build
cmake --build build
```

Run executable from the build folder (`parking_lot` or `parking_lot.exe`).

## Data Files

When the app runs, it creates these files in the project root:

- `active_tickets.csv`
- `parking_history.csv`

## Concepts Demonstrated

- OOP with domain models and a service class
- STL (`vector`, `unordered_map`, `algorithm`)
- Date-time handling with `std::time_t`
- Input validation and error handling
- CSV file read/write persistence
