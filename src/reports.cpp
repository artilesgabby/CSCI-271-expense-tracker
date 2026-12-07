// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury

#include "PennyPilot.h"

#include <iostream>
#include <utility>

using namespace std;

void showDashboard() {
    double totalIncome = 0;
    double totalExpenses = 0;

    // The amount is positive for either type. The type determines which sum it belongs to.
    for (int i = 0; i < countUsed; i++) {
        if (types[i] == "Income") totalIncome += amounts[i];
        else if (types[i] == "Expense") totalExpenses += amounts[i];
    }

    cout << "\n===== Dashboard =====\n"
         << "Total Transactions: " << countUsed << '\n'
         << "Total Income: $" << totalIncome << '\n'
         << "Total Expenses: $" << totalExpenses << '\n'
         << "Current Balance: $" << totalIncome - totalExpenses << '\n';
}

static void swapTransactions(int i, int j) {
    // The shared index links these four fields, so they must move together.
    swap(names[i], names[j]);
    swap(categories[i], categories[j]);
    swap(types[i], types[j]);
    swap(amounts[i], amounts[j]);
}

void sortByAmount() {
    if (countUsed < 2) {
        cout << "Fewer than two records to sort.\n";
        return;
    }

    // After each pass, the largest remaining amount is in its final position.
    for (int pass = 0; pass < countUsed - 1; pass++) {
        for (int j = 0; j < countUsed - pass - 1; j++) {
            if (amounts[j] > amounts[j + 1]) swapTransactions(j, j + 1);
        }
    }

    cout << "Transactions sorted successfully!\n";
    displayTransactions();
}
