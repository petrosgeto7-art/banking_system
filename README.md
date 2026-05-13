# 🏦 Simple Banking System

[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org/)
[![Qt](https://img.shields.io/badge/Qt-6.11-green.svg)](https://www.qt.io/)
[![MySQL](https://img.shields.io/badge/MySQL-8.0-orange.svg)](https://www.mysql.com/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A high-performance, GUI-based banking application built with **C++17**, **Qt Widgets**, and **MySQL**. This project was developed as a practical implementation of fundamental data structures for the **Design and Analysis of Data Structures and Algorithms (SEng2022)** course.

---

## 🌟 Overview

The Simple Banking System provides a robust platform for managing financial operations through a role-based access control (RBAC) system. It bridges the gap between theoretical data structures and real-world database persistence, ensuring efficient in-memory processing and reliable long-term storage.

![Banking System UI Mockup](./assets/banking_system_ui_mockup.png)

---

## 🚀 Key Features

### 🔐 Multi-Role Access Control
- **Admin**: Full system control, user management, and transaction auditing.
- **Manager**: Branch-level oversight and account approvals.
- **Accountant**: Transaction processing and financial reporting.
- **Customer**: Personal account management, transfers, and balance inquiries.

### 💳 Financial Operations
- **Account Management**: Create, update, and delete accounts.
- **Transactions**: Secure Deposits, Withdrawals, and Peer-to-Peer Transfers.
- **Audit Logs**: Real-time transaction history and status tracking.

### 📊 Modern Dashboard
- Interactive Stat Cards for quick financial insights.
- Real-time transaction queue monitoring.
- Dynamic search functionality (by ID or Name).

---

## 🏗️ Data Structures Implementation

This system is built upon core computer science principles to ensure optimal performance.

### 1. Singly Linked List (Account Management)
- **Use Case**: Primary in-memory storage for active bank accounts.
- **Logic**: Enables O(1) insertion at the tail and efficient linear traversal for reporting.
- **Algorithm**: Custom implementation in `src/core/LinkedList.cpp`.

### 2. FIFO Queue (Transaction Processing)
- **Use Case**: Asynchronous processing of financial requests.
- **Logic**: Ensures transactions are handled in the exact order they are received (First-In, First-Out).
- **Persistence**: Dequeued items are automatically synchronized with the MySQL database.

---

## 🛠️ Tech Stack

- **Core**: C++17
- **GUI Framework**: Qt 6.x (Widgets, Multimedia)
- **Database**: MySQL 8.0+
- **Build System**: qmake / Qt Creator
- **Data Structures**: Linked Lists, Queues, Custom Object Mappers

---

## ⚙️ Installation & Setup

### Prerequisites
- [Qt SDK](https://www.qt.io/download) (6.x recommended)
- [MySQL Server](https://dev.mysql.com/downloads/mysql/)
- [Qt MySQL Driver](https://doc.qt.io/qt-6/sql-driver.html#qmysql)

### Database Initialization
1. Start your MySQL server.
2. Execute the schema script:
   ```bash
   mysql -u your_username -p < database/schema.sql
   ```

### Build Instructions
1. Open `BankingSystem.pro` in **Qt Creator**.
2. Configure the project with your kit (MinGW/MSVC).
3. Update database credentials in `src/main.cpp`:
   ```cpp
   QString dbHost     = "localhost";
   QString dbName     = "banking_system";
   QString dbUser     = "root";
   QString dbPassword = "your_password";
   ```
4. Build and Run (**Ctrl+R**).

---

## 📂 Project Structure

```text
├── bin/                # Executable binaries
├── build/              # Build artifacts (MOC, Objects)
├── database/           # SQL schema and migration scripts
├── docs/               # Detailed project documentation
├── include/            # Header files
│   ├── core/           # Business logic & Data structures
│   ├── database/       # DB Management headers
│   └── ui/             # GUI component declarations
├── src/                # Implementation files
└── BankingSystem.pro   # Qt project configuration
```

---

## 👥 Development Team

| Name | ID |
| :--- | :--- |
| **Robel Nidaw** | DBU1700982 |
| **Petros Geto** | DBU1700964 |
| **Meaza Tibebu** | DBU1700855 |
| **Meron Shambelu** | DBU1700881 |

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
