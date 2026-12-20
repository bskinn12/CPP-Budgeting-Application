# 50/30/20 Budgeting Application

**Developer:** Brycen Skinner  
**Course:** SDEV 230 - C++ Programming  
**Project:** Final Project

## Project Description

The 50/30/20 Budgeting Application is a command-line application developed in C++ that helps users manage their personal finances using the 50/30/20 budgeting method. This method recommends allocating monthly income into three categories:

- **50% - Needs**
- **30% - Wants**
- **20% - Savings**

The application allows users to record their monthly income, track expenses, compare their actual spending to recommended budget allocations, and calculate their remaining balance. Users can also convert currency using current exchange rates retrieved from an external API and save or load their financial data using a text file.

## Features

- Enter and update monthly income.
- Record expenses with descriptions, amounts, and categories.
- Categorize expenses as needs, wants, or savings.
- View all recorded transactions.
- Display a detailed 50/30/20 budget summary.
- Calculate total expenses and remaining balance.
- Convert USD to other currencies using the Frankfurter exchange rate API.
- Save budget data to an external text file.
- Load previously saved budget data.
- Validate user input and handle errors to improve application stability.

## Technologies Used

- C++17
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- File Input/Output
- Exception Handling
- cpp-httplib
- nlohmann/json
- OpenSSL
- Frankfurter Currency Exchange API
- Visual Studio Code
- Git and GitHub

## Installation and Compilation (macOS)

### Prerequisites

- C++ compiler with C++17 support
- Homebrew
- OpenSSL
- Internet connection for currency conversion

The following instructions are intended for macOS.

### 1. Clone the Repository

```bash
git clone https://github.com/bskinn12/CPP-Budgeting-Application.git
cd CPP-Budgeting-Application
```

### 2. Install OpenSSL

```bash
brew install openssl@3
```

Ensure that `httplib.h` and `json.hpp` are included in the project directory.

### 3. Compile the Application 

```bash
clang++ -std=c++17 *.cpp -o budget \
-I"$(brew --prefix openssl@3)/include" \
-L"$(brew --prefix openssl@3)/lib" \
-lssl -lcrypto -pthread \
-framework CoreFoundation -framework Security
```

### 4. Run the Application

```bash
./budget
```

## Application Usage

The application displays the following menu:

1. Enter monthly income
2. Add expense
3. View transactions
4. View budget summary
5. Convert currency
6. Save budget data
7. Load budget data
8. Exit

Users navigate the application by entering the number corresponding to their desired action.

Budget data is saved to `data.txt` and can be loaded during future sessions.

## Architecture Overview

The application uses object-oriented programming to separate responsibilities into multiple classes.

| Class | Description |
|---|---|
| Transaction | Base class that stores common transaction information, including the description and amount. |
| Income | Derived class that represents the user's monthly income. |
| Expense | Derived class that represents an individual expense and its associated category. |
| Budget | Manages income, expenses, budget calculations, transaction displays, and file storage. |

The `Income` and `Expense` classes inherit from the `Transaction` class. The `Budget` class contains an `Income` object and a vector of `Expense` objects. The `main.cpp` file manages user interaction, menu navigation, input validation, and currency conversion.

## STL Integration

The application utilizes two primary Standard Template Library containers:

- `std::vector<Expense>` dynamically stores expenses without requiring a fixed-size array.
- `std::map<std::string, double>` stores currency codes and their corresponding exchange rates retrieved from the API.

These containers improve memory management, scalability, and code readability.

## Error Handling

The application implements defensive programming techniques to improve reliability, including:

- Validation of numeric user input.
- Prevention of invalid income and expense amounts.
- Validation of menu selections and expense categories.
- Validation of currency codes.
- Handling unsuccessful API requests.
- Exception handling for JSON parsing.
- Exception handling for saving and loading budget data.

## External API

The application uses the Frankfurter API to retrieve the latest available currency exchange rates.

API: https://api.frankfurter.dev

Exchange rates are retrieved in JSON format, stored in an STL map, and used to calculate converted currency amounts.