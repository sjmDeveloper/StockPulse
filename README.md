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

## Requirements

To build and run **StockPulse**, ensure your system meets the following software and library requirements:

* **Operating System:** Linux (Ubuntu 22.04+ / Debian-based distributions recommended), Windows, or macOS.
* **C++ Compiler:** GCC (`g++` 9+) or Clang (`clang++` 10+) with C++17 support.
* **Build Tool:** `CMake` (version 3.16 or higher).
* **Qt 6 Libraries:**
  * `qt6-base-dev` (Core & Widgets modules)
  * `libqt6sql6-sqlite` (Qt6 SQLite database driver)
* **Database Engine:** `SQLite3` (`libsqlite3-dev`)
## Quick Windows Setup & Installation

### Option A: Download Pre-built Release
1. Go to the [Releases](https://github.com) page.
2. Download the latest archive for Windows (`StockPulse-Windows.zip`).
3. Extract the archive and run `StockPulse.exe` (run `windeployqt.exe` on the executable if required to include necessary Qt DLLs).

### Option B: Build from Source on Windows
Choose one of the following development environments:
* **Official Qt Online Installer (Recommended):** Download the [Qt Installer](https://qt.io), select Qt 6.x with MinGW/MSVC and CMake, and add their `bin` directories to your Windows System PATH.
* **MSYS2:** Install [MSYS2](https://msys2.org), open the UCRT64 terminal, and run:
  ```bash
  pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-qt6-base
  ```
### Quick Install (Ubuntu / Debian)

You can install all required dependencies in one command:

```bash
sudo apt update && sudo apt install -y build-essential cmake qt6-base-dev libqt6sql6-sqlite libsqlite3-dev
```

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

The application automatically initializes a local SQLite database (`items.db`) with the following table structure:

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
