[README.md](https://github.com/user-attachments/files/30247538/README.md)
# 🚌 Bus Reservation & Ticketing Management System (C Language)

[![Language](https://img.shields.io/badge/Language-C99-blue.svg)](https://en.cppreference.com/w/c)
[![IDE](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-green.svg)](https://www.codeblocks.org/)
[![Memory](https://img.shields.io/badge/Memory-Dynamic%20Heap%20(realloc)-orange.svg)]()
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

> A high-performance, memory-optimized CLI bus reservation and ticketing software engineered in Standard C (C99). Features dynamic heap memory allocation (`realloc`), CSV file database serialization, 3-attempt security lockout protection, multi-payment processing, and ticket generation.

---

## 📌 Table of Contents

- [Overview](#-overview)
- [Key Features](#-key-features)
- [System Architecture](#-system-architecture)
- [Getting Started](#-getting-started)
- [Compilation & Execution](#-compilation--execution)
- [License](#-license)

---

## 🔍 Overview

The **Bus Reservation System** is a lightweight, reliable desktop application built for intercity bus transit management. It provides end-to-end handling of seat reservations, real-time availability tracking, security account lockout defense, ticket printing, and automated error logging.

---

## ✨ Key Features

- ⚡ **Dynamic Memory Management**: Utilizes `realloc()` for dynamic heap allocation, scaling memory per booking without hardcoded limits.
- 🔒 **Security Lockout Protocol**: 3-attempt login protection with a 10-minute (600-second) automated lockout timer (`time.h` / `difftime`).
- 💾 **Persistent File Database**: Serialization of active reservations to `bookings.txt` and append-only error logging to `error_log.txt`.
- 💳 **Multi-Payment Integration**: Supports Cash, Credit Card, and Mobile Payment state confirmations.
- 🎟️ **Ticket Generation**: Instant branded ticket generation for confirmed reservations.

---

## 🏗️ System Architecture

```
                     +---------------------------+
                     |    System Launch / Init   |
                     +-------------+-------------+
                                   |
                                   v
                     +---------------------------+
                     | Load Bookings (bookings.txt)
                     +-------------+-------------+
                                   |
                                   v
                     +---------------------------+
                     |     User Authentication   |
                     +-------------+-------------+
                                   |
           +-----------------------+-----------------------+
           |                                               |
           v (Failed 3x)                                   v (Valid Credentials)
+-----------------------+                       +-----------------------+
|  Account Lockout      |                       |   Main Command Loop   |
| (600s Timer Lockout)  |                       | 1. View Bus List      |
+-----------------------+                       | 2. Book Seat          |
                                                | 3. View Reservations  |
                                                | 4. Cancel Seat        |
                                                | 5. Print Ticket       |
                                                +-----------------------+
```

---

## 🚀 Getting Started

### Prerequisites

1. GCC Compiler (MinGW for Windows or GCC on Linux/macOS).
2. Code::Blocks IDE (Optional, project file `src/bus_reservetion11.cbp` included).

---

## 💻 Compilation & Execution

### Using GCC Terminal

```bash
gcc src/main.c -o bus_reservation.exe
./bus_reservation.exe
```

### Admin Credentials
- **Username**: `admin`
- **Password**: `0000`

---

## 📜 License

This project is licensed under the [MIT License](LICENSE).
