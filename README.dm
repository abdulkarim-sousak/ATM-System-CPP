# 🏧 ATM System (C++)

A **Command Line Interface (CLI)** application that simulates an ATM machine. Built with C++, it demonstrates file handling, structured data, vectors, and input validation.

---

## Features

### Authentication
- Login using **Account Number** and **PIN**.
- Reads client data from `Clients.txt` and verifies credentials.

### Main Operations
- **Quick Withdraw** – Predefined amounts: 20, 50, 100, 200, 400, 600, 800, 1000.
- **Normal Withdraw** – Enter any amount (multiple of 5) with balance check.
- **Deposit** – Add a positive amount to the balance.
- **Check Balance** – Display the current balance of the logged‑in client.
- **Logout** – Return to the login screen.

---

## Technical Implementation

- **Data Storage** – Flat file `Clients.txt` with custom delimiter `#//#`.
- **Memory Management** – `std::vector` to hold client records dynamically.
- **String Parsing** – `SplitString()` function converts a line into a `sClient` struct.
- **Formatting** – `<iomanip>` for clean, aligned console output.
- **Validation** – Withdraw amount must be a multiple of 5; deposit amount must be positive; sufficient balance is checked.

---

## File Structure

| File          | Description                                                                 |
|---------------|-----------------------------------------------------------------------------|
| `main.cpp`    | Complete source code of the ATM system.                                     |
| `Clients.txt` | Client records stored as: <br> `AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance` |

> **Note:** The program assumes `Clients.txt` already exists with at least one client.

---

## Usage Instructions

1. **Compile** the code using any C++ compiler (C++11 or later).
2. **Run** the executable.
3. **Login** with an existing account:
