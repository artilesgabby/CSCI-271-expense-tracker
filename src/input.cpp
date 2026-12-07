// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury

#include "PennyPilot.h"

#include <cmath>
#include <iostream>
#include <sstream>

using namespace std;

string readText(string prompt) {
    string text;
    do {
        cout << prompt;
        if (!getline(cin, text)) return "";
    } while (text.find_first_not_of(" \t") == string::npos);
    return text;
}

// Read one whole line so an entry like "12abc" can be rejected.
double readAmount() {
    while (cin) {
        istringstream line(readText("Amount in dollars: $"));
        double amount;
        char extra;
        if (line >> amount && !(line >> extra) && isfinite(amount) && amount > 0)
            return amount;
        if (cin) cout << "Enter a positive number.\n";
    }
    return 0;
}

void enterDetails(int i) {
    string name = readText("Name: ");
    string category = readText("Category: ");
    string type = readText("1. Income   2. Expense: ");
    while (cin && type != "1" && type != "2")
        type = readText("Enter 1 or 2: ");
    double amount = readAmount();
    // Commit all four fields only after the input has been read successfully.
    if (!cin) return;
    names[i] = name;
    categories[i] = category;
    types[i] = (type == "1") ? "Income" : "Expense";
    amounts[i] = amount;
}

void addTransaction() {
    if (countUsed == CAPACITY) {
        cout << "Tracker full. Delete a record to make room.\n";
        return;
    }
    // The active count is also the index of the next free slot.
    enterDetails(countUsed);
    if (cin) countUsed++;
}
