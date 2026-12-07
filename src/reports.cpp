#include "PennyPilot.h"

#include <iostream>
#include <utility>

using namespace std;

static double totalFor(string type) {
    double total = 0;
    for (int i = 0; i < countUsed; i++)
        if (types[i] == type) total += amounts[i];
    return total;
}

void showDashboard() {
    double income = totalFor("Income");
    double expenses = totalFor("Expense");
    cout << "\n---------------- PENNYPILOT ----------------\n"
         << "Income: $" << income << "   Expenses: $" << expenses
         << "   Balance: $" << income - expenses << '\n';
}

static void swapTransactions(int i, int j) {
    swap(names[i], names[j]);
    swap(categories[i], categories[j]);
    swap(types[i], types[j]);
    swap(amounts[i], amounts[j]);
}

void sortByAmount() {
    // Each pass moves the largest remaining amount to the right.
    for (int end = countUsed - 1; end > 0; end--)
        for (int i = 0; i < end; i++)
            if (amounts[i] > amounts[i + 1]) swapTransactions(i, i + 1);
    if (countUsed < 2) cout << "Fewer than two records to sort.\n";
    else displayTransactions();
}

void categorySpotlight() {
    string category = readText("Expense category (example: Food): ");
    double spent = 0;
    int matches = 0;
    // Keep searching after each match so every purchase is included.
    for (int i = 0; i < countUsed; i++) {
        if (categories[i] == category && types[i] == "Expense") {
            printRow(i);
            spent += amounts[i];
            matches++;
        }
    }
    cout << matches << " purchase(s) in " << category << " | Total: $" << spent << '\n';
}

void previewPurchase() {
    double balance = totalFor("Income") - totalFor("Expense");
    double price = readAmount();
    if (!cin) return;
    cout << "Current balance: $" << balance << " | After purchase: $" << balance - price << '\n';
    if (price > balance) cout << "You would be short by $" << price - balance << ".\n";
}
