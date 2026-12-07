// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
// Study excerpt from ClearLedger.cpp. Compile ClearLedger.cpp to run the program.

// Presenter: Angelo
// Listing, searching, updating, and deleting transactions

void displayTransaction() {
    cout << "\n===== All Transactions =====" << endl;
    if (countUsed == 0) {
        cout << "No transactions found." << endl;
        return;
    }
    for (int i = 0; i < countUsed; i++) {
        cout << "Transaction #" << i + 1 << endl;
        cout << "Name: " << names[i] << endl;
        cout << "Category: " << categories[i] << endl;
        cout << "Type: " << types[i] << endl;
        cout << "Amount: $" << amounts[i] << endl;
        cout << "------------------------" << endl;
    }
}

int searchByNAME() {
    string searchName;
    cout << "\n===== Search Transaction =====" << endl;
    if (countUsed == 0) {
        cout << "No transactions found." << endl;
        return -1;
    }
    cout << "Enter transaction name: ";
    if (!getline(cin, searchName)) {
        return -1;
    }
    for (int i = 0; i < countUsed; i++) {
        if (names[i] == searchName) {
            return i;
        }
    }
    cout << "Transaction not found." << endl;
    return -1;
}

void updateTransaction() {
    cout << "\n===== Update Transaction =====" << endl;
    int index = searchByNAME();
    if (index == -1) {
        return;
    }
    // Reuse the same input checks as adding a record.
    if (!readDetails(index)) {
        return;
    }
    cout << "Transaction updated successfully!" << endl;
}

void deleteTransaction() {
    cout << "\n===== Delete Transaction =====" << endl;
    int index = searchByNAME();
    if (index == -1) {
        return;
    }
    // Shift all four fields left to fill the deleted record's slot.
    for (int i = index; i < countUsed - 1; i++) {
        names[i] = names[i + 1];
        categories[i] = categories[i + 1];
        types[i] = types[i + 1];
        amounts[i] = amounts[i + 1];
    }
    countUsed--;
    cout << "Transaction deleted successfully!" << endl;
}
