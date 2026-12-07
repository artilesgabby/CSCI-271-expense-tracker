// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury

#include "PennyPilot.h"

#include <iomanip>
#include <iostream>

using namespace std;

void printRow(int i) {
    cout << left << setw(22) << names[i] << setw(16) << categories[i]
         << setw(10) << types[i] << right << "$" << amounts[i] << '\n';
}

void displayTransactions() {
    if (countUsed == 0) cout << "No transactions yet.\n";
    else cout << left << setw(22) << "NAME" << setw(16) << "CATEGORY"
              << setw(10) << "TYPE" << "AMOUNT\n";
    for (int i = 0; i < countUsed; i++) printRow(i);
}

int searchByName(string name) {
    for (int i = 0; i < countUsed; i++)
        if (names[i] == name) return i;
    return -1;
}

void deleteTransaction(int index) {
    // Fill the gap by copying each later record one place to the left.
    for (int i = index; i < countUsed - 1; i++) {
        names[i] = names[i + 1];
        categories[i] = categories[i + 1];
        types[i] = types[i + 1];
        amounts[i] = amounts[i + 1];
    }
    countUsed--;
}
