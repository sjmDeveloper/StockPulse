# StockPulse

A lightweight, high-performance desktop inventory management application built with **C++** and **Qt 6**. StockPulse provides a clean interface for tracking product stock, pricing, and quantities with local **SQLite** database persistence.

## Screenshots

![StockPulse Main Interface](photosApp/table.png)

## Features

* **Inventory Management:** Add and track items with attributes for `Name`, `Price`, and `Count`.
* **Local Persistence:** Integrated **SQLite** database using `QtSql` to store and retrieve inventory records reliably.
* **Responsive UI:** Dynamic grid-based layout built with `Qt Widgets` and `QTableWidget` that scales cleanly on window resize or maximization.
* **Cross-Platform Build:** Configured using **CMake** for streamlined compilation on Linux and other desktop environments.

## Tech Stack

* **Language:** C++ (C++17/C++20)
* **Framework:** Qt 6 (`Core`, `Widgets`, `Sql`)
* **Database:** SQLite3
* **Build System:** CMake

## Prerequisites

Make sure you have the following installed on your system (Linux):

* C++ Compiler (`g++` or `clang++`)
* `CMake` (version 3.16 or higher)
* `Qt 6` development libraries (including `qt6-base-dev` and SQLite drivers)

## Build & Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com/sjmDeveloper/StockPulse
   cd StockPulse
   ```

2. **Create a build directory and configure with CMake:**
   ```bash
   mkdir build && cd build
   cmake ..
   ```

3. **Compile the project:**
   ```bash
   cmake --build .
   ```

4. **Run the application:**
   ```bash
   ./StockPulse
   ```

## Database Schema

The application automatically initializes a local SQLite database (`stockpulse.db`) with the following table structure:

| Column | Type | Description |
| :--- | :--- | :--- |
| `id` | `INTEGER` | Primary key (Auto-increment) |
| `Name` | `TEXT` | Product name |
| `Price` | `REAL` | Unit price of the item |
| `Count` | `INTEGER` | Available stock quantity |

## Roadmap

- [x] Basic UI layout and responsive resizing
- [x] Custom `QDialog` for adding new inventory items
- [x] SQLite integration and `QTableWidget` data binding
- [ ] Edit and delete existing inventory records
- [ ] Search and filter functionality
- [ ] Export inventory reports to CSV
