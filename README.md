# Bank Management System (C++)

A console banking system built with Object-Oriented Programming, using text files for storage. The repository also includes a simple standalone ATM program.

## Features

- **Clients:** list, add, update, delete and find.
- **Transactions:** deposit, withdraw, transfer, total balances and transfer log.
- **Users:** add, update, delete and find, with bitwise permissions.
- **Login:** limited to 3 attempts, with a login register.
- **Currency:** list, find, update rates and exchange between currencies.
- **ATM:** quick withdraw, normal withdraw, deposit and balance check.

## Concepts

C++, classes and inheritance, static methods, file handling, enums, bitwise operations.

## Project Structure

| Path | Content |
|---|---|
| `Core/` | Domain classes (person, client, user, currency) |
| `Screens/` | Console screens for each feature |
| `Lib/` | Helper classes (string, date, input validation, utility) |
| `Resource/` | Data files |
| `Pank_Project.C++` | Entry point of the banking system |
| `Project4ATM.C++` | Standalone ATM program |

## Getting Started

Requirements: Windows and Visual Studio with the C++ workload.

```bash
git clone https://github.com/Moemeen-Hamdy/BankProject.git
```

1. Create an empty C++ project in the cloned folder.
2. Add the headers and `Pank_Project.C++` (renamed to `.cpp`). Add only one entry-point file, since each has its own `main`.
3. Run with the project folder as the working directory so `Resource/` is found.

> Passwords are obfuscated with a simple character shift for learning purposes. This is not real encryption.
