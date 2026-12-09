# ClearLedger - Financial Expense Tracker

**Course:** CSCI 271  
**Team Members:** Angelo, Gabby, Laury, and Omar  
**Programming Language:** C++

## Introduction

Hello! Our names are Angelo, Gabby, Laury, and Omar, and this is our CSCI 271 Financial Expense Tracker called ClearLedger. We used C++ as the coding language to write a program that allows users to manage, manipulate and keep track of their everyday income and expenses.

The purpose of ClearLedger is to provide users with a simple and organized interface that allows them to manage their finances, monitor their spending habits, and calculate their current balance.

## How It Works

The program prompts the user to enter a number between 1 and 9, with each number corresponding to a different function.

1. **Show Dashboard** - Displays total income, total expenses, current balance, and the number of transactions.
2. **Add Transaction** - Allows the user to enter a transaction name, category, type, and amount.
3. **Display Transactions** - Displays all currently stored transactions.
4. **Search Transaction** - Searches for a specific transaction by name.
5. **Update Transaction** - Allows the user to modify an existing transaction.
6. **Delete Transaction** - Removes a selected transaction.
7. **Sort by Amount** - Sorts transactions from the lowest to the highest amount.
8. **Save to File** - Saves transactions to a text file for future use.
9. **Exit** - Terminates the program.


## How to manually compile the program

Compile the program:

```bash
g++ ClearLedger.cpp -o ClearLedger
```

Run on Windows using PowerShell:

```powershell
.\ClearLedger.exe
```

Run on Linux or macOS:

```bash
./ClearLedger
```



## Who's Covering What

| Person | File | What to Cover |
| --- | --- | --- |
| Angelo | [main.cpp](src/main.cpp) | Main function, menu, input handling, loading and saving transactions |
| Gabriela | [input.cpp](src/input.cpp) | Reading and validating input, adding transactions |
| Laury | [records.cpp](src/records.cpp) | Displaying, searching, updating, and deleting transactions |
| Omar | [reports.cpp](src/reports.cpp) | Bubble sort, swapping all four fields, and dashboard calculations |
