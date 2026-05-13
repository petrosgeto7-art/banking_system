# Simple Banking System — Project Documentation

## Course Information
- **Course**: Design and Analysis of Data Structures and Algorithms (SEng2022)
- **Project**: Simple Banking System Using C++ and Data Structures
- **Institution**: College of Computing, Department of Software Engineering

## Team Members
| Name | ID Number |
|------|-----------|
| Robel Nidaw | DBU1700982 |
| Petros Geto | DBU1700964 |
| Meaza Tibebu | DBU1700855 |
| Meron Shambelu | DBU1700881 |

**Submitted to**: Mr. Bekele  
**Submission Date**: 27/6/2018

---

## 1. System Overview

A GUI-based banking application built with C++, Qt Widgets, and MySQL that demonstrates practical use of fundamental data structures.

### Technology Stack
| Component | Technology |
|-----------|-----------|
| Language | C++17 |
| GUI | Qt Widgets (QPushButton, QLineEdit, QTableWidget, etc.) |
| Database | MySQL with Qt SQL Module (QSqlDatabase, QSqlQuery) |
| Build | qmake (.pro project file) |

---

## 2. How the Linked List is Used

### Purpose
The **singly linked list** is the primary in-memory data structure for managing bank accounts. Each node stores an `Account` object and a pointer to the next node.

### Structure
```
Node: { Account data, Node* next }

HEAD -> [Account 1 | *] -> [Account 2 | *] -> [Account 3 | NULL]
```

### Operations & Complexity
| Operation | Method | Time Complexity | Description |
|-----------|--------|----------------|-------------|
| Insert | `insert()` | O(1) | Append at tail using tail pointer |
| Delete | `remove()` | O(n) | Linear search + pointer rewiring |
| Search by ID | `search()` | O(n) | Linear search traversal |
| Search by Name | `searchByName()` | O(n) | Case-insensitive linear search |
| Get All | `getAll()` | O(n) | Full traversal into QVector |
| Update | `update()` | O(n) | Search + modify in-place |

### Files
- `include/LinkedList.h` — Node struct and LinkedList class declaration
- `src/LinkedList.cpp` — Full implementation with algorithm comments

---

## 3. How the Queue is Used

### Purpose
The **FIFO queue** manages transaction processing. Every deposit, withdrawal, and transfer is first enqueued, then processed sequentially.

### Structure
```
FRONT -> [Transaction 1 | *] -> [Transaction 2 | *] -> [Transaction 3 | NULL] <- REAR

Enqueue at REAR, Dequeue from FRONT (First-In, First-Out)
```

### Operations & Complexity
| Operation | Method | Time Complexity | Description |
|-----------|--------|----------------|-------------|
| Enqueue | `enqueue()` | O(1) | Add to rear |
| Dequeue | `dequeue()` | O(1) | Remove from front |
| Peek | `peek()` | O(1) | View front element |
| Check Empty | `isEmpty()` | O(1) | Check size counter |

### Transaction Flow
```
User clicks "Deposit $100"
    → Bank::deposit() validates input
    → Updates Account in LinkedList (in-memory)
    → Creates Transaction object
    → Enqueues into TransactionQueue
    → processTransactions() dequeues in FIFO order
    → DatabaseManager persists to MySQL
```

### Files
- `include/TransactionQueue.h` — QueueNode struct and TransactionQueue class
- `src/TransactionQueue.cpp` — Full implementation

---

## 4. How Database Replaces File Handling

### Mapping Table

| File Handling (Traditional) | Database (Modern) |
|---|---|
| `ofstream file("accounts.txt")` | `QSqlDatabase::addDatabase("QMYSQL")` |
| `file << account_data` | `INSERT INTO accounts VALUES(...)` |
| `file >> account_data` (line by line) | `SELECT * FROM accounts WHERE id = ?` |
| `file.seekg()` / search through file | `WHERE` clause with indexed columns |
| `file.close()` | `db.close()` |
| Rewrite entire file for update | `UPDATE accounts SET balance = ? WHERE id = ?` |
| Delete = rewrite without record | `DELETE FROM accounts WHERE id = ?` |

### Advantages of Database over Files
1. **ACID Compliance**: Transactions are atomic and consistent
2. **Concurrent Access**: Multiple users can access simultaneously
3. **Indexing**: O(log n) lookups vs O(n) file scanning
4. **Constraints**: Data integrity enforced at schema level
5. **Normalization**: Eliminates data redundancy

### Files
- `database/schema.sql` — CREATE TABLE statements
- `include/DatabaseManager.h` — Class declaration
- `src/DatabaseManager.cpp` — All CRUD operations

---

## 5. System Architecture

### Class Diagram
```
┌─────────────┐     ┌──────────────────┐     ┌─────────────────┐
│  MainWindow │────>│      Bank        │────>│ DatabaseManager │──> MySQL
│  (Qt GUI)   │     │  (Controller)    │     │ (Qt SQL)        │
└─────────────┘     │                  │     └─────────────────┘
                    │  ┌────────────┐  │
                    │  │ LinkedList │  │  ← In-memory account storage
                    │  │ (Accounts) │  │
                    │  └────────────┘  │
                    │  ┌────────────┐  │
                    │  │   Queue    │  │  ← FIFO transaction processing
                    │  │  (Trans.)  │  │
                    │  └────────────┘  │
                    └──────────────────┘
```

### Classes
| Class | File | Responsibility |
|-------|------|---------------|
| `Account` | Account.h/.cpp | Data model for bank account |
| `Transaction` | Transaction.h/.cpp | Data model for transaction |
| `Node` | LinkedList.h | Linked list node (Account + next pointer) |
| `LinkedList` | LinkedList.h/.cpp | Singly linked list operations |
| `QueueNode` | TransactionQueue.h | Queue node (Transaction + next pointer) |
| `TransactionQueue` | TransactionQueue.h/.cpp | FIFO queue operations |
| `Bank` | Bank.h/.cpp | Main controller coordinating all components |
| `DatabaseManager` | DatabaseManager.h/.cpp | MySQL CRUD via Qt SQL |
| `MainWindow` | MainWindow.h/.cpp | Qt Widgets GUI |

---

## 6. Build & Run Instructions

### Prerequisites
1. **Qt 5.x or 6.x** with Qt SQL module
2. **MySQL Server** installed and running
3. **Qt MySQL driver** (`QMYSQL` plugin)

### Setup Database
```sql
-- Run in MySQL:
SOURCE database/schema.sql;
```

### Build
```bash
# Using qmake:
qmake BankingSystem.pro
make            # Linux/Mac
nmake           # Windows with MSVC
mingw32-make    # Windows with MinGW

# Or open BankingSystem.pro in Qt Creator and build
```

### Configure Database Connection
Edit `src/main.cpp` and update:
```cpp
QString dbHost     = "localhost";
int     dbPort     = 3306;
QString dbName     = "banking_system";
QString dbUser     = "root";
QString dbPassword = "your_password";
```

---

## 7. Sample Test Cases

| # | Test Case | Input | Expected Result |
|---|-----------|-------|----------------|
| 1 | Create Account | Name: "Robel", Balance: 1000 | Account #1 created, added to LinkedList and DB |
| 2 | Create Account (empty name) | Name: "", Balance: 500 | Error: "Name cannot be empty" |
| 3 | Deposit | Account: #1, Amount: 500 | Balance becomes 1500, transaction enqueued & processed |
| 4 | Withdraw | Account: #1, Amount: 200 | Balance becomes 1300 |
| 5 | Withdraw (insufficient) | Account: #1, Amount: 5000 | Error: "Insufficient balance" |
| 6 | Transfer | From: #1, To: #2, Amount: 300 | #1 decreases by 300, #2 increases by 300 |
| 7 | Transfer (same account) | From: #1, To: #1 | Error: "Cannot transfer to same account" |
| 8 | Search (by ID) | ID: 1 | Displays account #1 details via linear search |
| 9 | Search (not found) | ID: 999 | "Account not found" |
| 10 | Delete Account | Select #1, confirm | Removed from LinkedList and DB |
| 11 | Display All | Click "All Accounts" | Table shows all accounts from LinkedList |
| 12 | Balance Inquiry | Search account #2 | Shows current balance |

---

## 8. GUI Features

- **Dashboard**: Total accounts, total balance, pending queue, recent transactions
- **Create Account**: Form with name and initial balance inputs
- **Deposit/Withdraw**: Forms with account ID and amount
- **Transfer**: Form with source, target, and amount
- **All Accounts**: Table view with delete functionality
- **Search**: Search by account ID or name using linked list linear search
- **Status Bar**: Success/error messages with color coding

---

## 9. References

1. Sahni, S. (2005). *Data Structures, Algorithms, and Applications in C++*. Universities Press.
2. Weiss, M. A. (2014). *Data Structures and Algorithm Analysis in C++*. Pearson Education.
3. Stroustrup, B. (2013). *Programming: Principles and Practice Using C++*. Addison-Wesley.
4. Qt Documentation: https://doc.qt.io/
5. MySQL Documentation: https://dev.mysql.com/doc/
