# 📚 Object-Oriented Library Management System (C++)

A modular, console-based library administration system built in **C++** using Object-Oriented Programming (OOP), custom file persistence, and structured screen separation.

## ✨ Key Features

- **Book Inventory Management:** Add, search, update, delete, and list books with availability/copy tracking.
- **Member & Patron Management:** Register, update, search, and manage library members and borrowing records.
- **Borrowing & Return Workflows:** Issue and return books with validation rules, due-date tracking, and status updates.
- **Authentication & Role Permissions:** User login system with access control across administrative screens.
- **Reusable OOP Utilities:** Built on modular helper libraries for date calculations, string parsing, and input validation.

## 🏗️ Architecture

- **Core Domain & Data Layer:** Entity and business-logic classes handling book, member, loan, and user persistence via delimited text files (`#//#`).
- **Utility & Validation Layer:** Custom date, string, and input-validation helper classes.
- **UI / Screen Layer:** Dedicated screen classes inheriting from a base screen header component for consistent console navigation.

## 🛠️ Tech Stack
- **Language:** C++
- **IDE:** Microsoft Visual Studio
- **Persistence:** Delimited text files
