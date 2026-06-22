# 🏦 Core-Banking Management System

![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![OOP](https://img.shields.io/badge/Architecture-OOP--Based-blue?style=for-the-badge)
![Data Persistence](https://img.shields.io/badge/Data-File__I/O-green?style=for-the-badge)
![UI](https://img.shields.io/badge/Interface-Console-orange?style=for-the-badge)

> A robust, fundamentals-first Core Banking System built entirely in Raw C++. This project demonstrates a deep understanding of Object-Oriented Programming (OOP), secure data handling, custom algorithm implementation, and clean architecture principles.

## 📖 Project Overview

This project is a comprehensive console-based application designed to simulate real-world banking operations and currency exchange. Rather than relying on high-level frameworks, this system was built from the ground up to solidify foundational backend development concepts. It features a layered architecture separating UI screens, business logic, and a file-based data access layer.

## ✨ Key Features & Modules

### 🔐 1. Authentication & Authorization (User Management)
* **Secure Login System:** Validates user credentials with session tracking.
* **Role-Based Access Control (RBAC):** Granular permissions system using bitwise operations (`enPermissions`) to restrict access to specific screens (e.g., Only admins can manage users).
* **Login Register:** Tracks and logs all system logins with timestamps and user details.
* **Full CRUD Operations:** Manage bank employees/users with full control over their permissions.

### 💰 2. Core Banking Operations
* **Client Management:** Add, Update, Delete, and Find bank clients safely.
* **Transactions Handling:**
    * Deposit & Withdraw with strict balance validation.
    * Fund Transfers between client accounts.
* **Financial Reporting:** Generate comprehensive Transfer Logs and view Total System Balances.

### 💱 3. Currency Exchange Module
* **Live-like Rates:** View a complete list of global currencies and their rates against the USD.
* **Currency Calculator:** Convert amounts between any two currencies seamlessly.
* **Rate Management:** Authorized users can update currency exchange rates dynamically.

## 🧠 Technical Highlights (Why this stands out)

* **Custom Utility Libraries:** Instead of relying heavily on standard libraries, custom utility classes (`clsDate`, `clsString`, `clsUtil`) were developed to handle complex date validations, string parsing, and data manipulation, showcasing strong algorithmic problem-solving.
* **Advanced OOP Principles:** Heavy utilization of Inheritance (`clsPerson` -> `clsUser` / `clsBankClient`), Encapsulation, Polymorphism, and Abstraction to maintain a clean, modular, and scalable codebase.
* **Custom Data Persistence:** Implemented a robust File I/O system to persist Clients, Users, Currencies, and Logs using specialized serialization/deserialization techniques (delimited by `#//#`).
* **Robust Input Validation:** A dedicated `clsInputValidate` class ensures the system never crashes due to invalid user inputs (type safety, range checking, date validation).

## 📐 System Architecture

The application is structured to strictly decouple data access from the presentation layer:
1.  **Presentation Layer:** Dynamic UI screens built with `clsScreen` inheritance (e.g., `clsMainScreen`, `clsTransferScreen`).
2.  **Business Logic Layer:** Core entities holding state and behavior (`clsBankClient`, `clsUser`, `clsCurrency`).
3.  **Data Access Layer:** File handlers integrated within the business objects to manage CRUD operations with `.txt` databases.

## 🚀 Getting Started

### Prerequisites
* A C++ compiler (e.g., GCC/MinGW, MSVC).
* An IDE like Visual Studio, CLion, or VS Code.

### Compilation & Execution
1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/mohamedadel1000/BankProject.git](https://github.com/mohamedadel1000/BankProject.git)
    cd BankProject
    ```
2.  **Compile the code:**
    Using G++:
    ```bash
    g++ -o BankSystem main.cpp
    ```
    *(Note: Ensure all `.h` and `.cpp` files are included in your build path if compiling manually).*
3.  **Run the application:**
    ```bash
    ./BankSystem
    ```

## 📂 Project Structure Snapshot
* `cls*.h / cpp` - Class files encapsulating business logic and UI screens.
* `Global.h` - Manages the current logged-in user session.
* `*.txt` - Flat-file databases acting as the persistence layer.

## 🔐 Default Credentials (for Testing)

To log into the system and explore different permission levels, you can use the following pre-configured credentials (stored in `Users.txt`):

| Username | Password | Permissions | Description |
| :--- | :--- | :--- | :--- |
| `Admin` | `1234` | **Full Access** (Static Code -1) | Has access to all system screens, including user management and currency exchange. |
| `User4` | `1234` | **Custom Access** | Limited permissions based on assigned bitwise flags. |

> 💡 *Note: Since this system uses flat-file storage (`.txt`) for dynamic data persistence, you can also manually view, edit, or add users directly inside the `Users.txt` file using the `#//#` delimiter.*

## 🤝 Connect with Me
Developed by **Mohamed Adel** Looking for an ambitious backend developer with a rock-solid foundation? Let's connect!
[![LinkedIn](https://img.shields.io/badge/linkedin-%230077B5.svg?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/mohamed-adel-531b5b414)
[![GitHub](https://img.shields.io/badge/github-%23121011.svg?style=for-the-badge&logo=github&logoColor=white)](https://github.com/mohamedadel1000)

---
⭐️ *If you found this implementation insightful, please consider giving it a star!*