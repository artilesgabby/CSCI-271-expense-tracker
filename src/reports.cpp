// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
// Study excerpt from ClearLedger.cpp. Compile ClearLedger.cpp to run the program.

// Presenter: Omar
// Dashboard calculations and bubble sort

void showDashboard() {
    double totalIncome = 0;
    double totalExpenses = 0;
    double balance = 0;
    for (int i = 0; i < countUsed; i++) {
        if (types[i] == "Income") {
            totalIncome += amounts[i];
        }
        else if (types[i] == "Expense") {
            totalExpenses += amounts[i];
        }
    }
    balance = totalIncome - totalExpenses;
    cout << "\n===== Dashboard =====" << endl;
    cout << "Total Transactions: " << countUsed << endl;
    cout << "Total Income: $" << totalIncome << endl;
    cout << "Total Expenses: $" << totalExpenses << endl;
    cout << "Current Balance: $" << balance << endl;
}

void sortByAmount() {
    cout << "\n===== Sort By Amount =====" << endl;
    if (countUsed == 0) {
        cout << "No transactions found." << endl;
        return;
    }
    // Each pass leaves the largest remaining amount at the right.
    for (int i = 0; i < countUsed - 1; i++) {
        for (int j = 0; j < countUsed - i - 1; j++) {
            if (amounts[j] > amounts[j + 1]) {
                // Move all four fields together so each record stays intact.
                double tempAmount = amounts[j];
                amounts[j] = amounts[j + 1];
                amounts[j + 1] = tempAmount;
                string tempName = names[j];
                names[j] = names[j + 1];
                names[j + 1] = tempName;
                string tempCategory = categories[j];
                categories[j] = categories[j + 1];
                categories[j + 1] = tempCategory;
                string tempType = types[j];
                types[j] = types[j + 1];
                types[j + 1] = tempType;
            }
        }
    }
    cout << "Transactions sorted successfully!" << endl;
    displayTransaction();
}
