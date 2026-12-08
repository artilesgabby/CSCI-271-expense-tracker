# ClearLedger - Financial Expense Tracker

**Course:** CSCI 271  
**Team Members:** Angelo, Gabby, Laury, and Omar  
**Programming Language:** C++

## Introduction

Hello! Our names are Angelo, Gabby, Laury, and Omar, and this is our CSCI 271 Financial Expense Tracker called ClearLedger. We used C++ as the coding language to allow users to manage, manipulate and keep track of their everyday income and expenses.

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

## Who’s covering what

I’ll run the live C++ demo and explain sorting and the dashboard. Focus on what your functions do, how they work, and why the code is set up that way.

| Person | File | What to cover |
| --- | --- | --- |
| Angelo | [main.cpp](src/main.cpp) | Menu, demo mode, and loading and saving |
| Gabriela | [input.cpp](src/input.cpp) | Reading and validating input before adding or updating |
| Laury | [records.cpp](src/records.cpp) | Listing, finding, updating, and deleting transactions |
| Omar (me) | [reports.cpp](src/reports.cpp) | Bubble sort, swapping all four fields, and calculating the balance |

[ClearLedger.cpp](ClearLedger.cpp) is the full program. The files in `src/` are study excerpts with the same presenter labels. If we edit a section, let's keep its excerpt in sync.

- [Code guide](https://docs.google.com/document/d/18qAavmdCNjTfoxgVNgra_n6L33mrv3BadA0v94-u83M/edit)
- [Google Slides](https://docs.google.com/presentation/d/1Wjj7JWY2FBxtJPCUah-XF_uLKj9-UNABiy1ZK6I4DTw/edit) or [PowerPoint copy](ClearLedger-Presentation.pptx)
