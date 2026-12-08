// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
// Study excerpt from ClearLedger.cpp. Compile ClearLedger.cpp to run the program.

// Presenter: Angelo
// Startup, the menu, and saving and loading records

int main() {
    // Demo mode reads the practice file and leaves the saved ledger alone.
    cout << "Start in demo mode? (y/n): ";
    string answer;
    if (!getline(cin, answer)) {
        return 0;
    }
    bool demoMode = answer == "y" || answer == "Y";
    if (demoMode) {
        loadFromFile("examples.txt");
    }
    else {
        loadFromFile("clearledger_data.txt");
    }

    int choice = 0;
    do {
        showMenu();
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            choice = 0;
        }
        // Consume the rest of this line before a function reads a full name.
        string restOfLine;
        getline(cin, restOfLine);
        if (hasText(restOfLine)) {
            choice = 0;
        }
        if (choice == 1) {
            showDashboard();
        }
        else if (choice == 2) {
            addTransaction();
        }
        else if (choice == 3) {
            displayTransaction();
        }
        else if (choice == 4) {
            int index = searchByNAME();
            if (index != -1) {
                cout << "Name: " << names[index] << endl;
                cout << "Category: " << categories[index] << endl;
                cout << "Type: " << types[index] << endl;
                cout << "Amount: $" << amounts[index] << endl;
            }
        }
        else if (choice == 5) {
            updateTransaction();
        }
        else if (choice == 6) {
            deleteTransaction();
        }
        else if (choice == 7) {
            sortByAmount();
        }
        else if (choice == 8) {
            if (demoMode) {
                cout << "Demo changes are temporary." << endl;
            }
            else {
                saveToFile();
            }
        }
        else if (choice == 9) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice" << endl;
        }
    } while (choice != 9);
    return 0;
}

void showMenu() {
    cout << "\n===== Financial Expense Tracker =====" << endl;
    cout << "1. Show Dashboard" << endl;
    cout << "2. Add Transaction" << endl;
    cout << "3. Display Transactions" << endl;
    cout << "4. Search Transaction" << endl;
    cout << "5. Update Transaction" << endl;
    cout << "6. Delete Transaction" << endl;
    cout << "7. Sort by Amount" << endl;
    cout << "8. Save to File" << endl;
    cout << "9. Exit" << endl;
}

void loadFromFile(string filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        return;
    }

    // Read one record in the same order that saveToFile writes it.
    string restOfLine;
    while (countUsed < SIZE &&
           getline(inFile, names[countUsed]) &&
           getline(inFile, categories[countUsed]) &&
           getline(inFile, types[countUsed]) &&
           inFile >> amounts[countUsed]) {
        getline(inFile, restOfLine);
        countUsed++;
    }
    inFile.close();
}

void saveToFile() {
    cout << "\n===== Save To File =====" << endl;
    ofstream outFile("clearledger_data.txt");
    if (!outFile) {
        cout << "Error opening file." << endl;
        return;
    }
    for (int i = 0; i < countUsed; i++) {
        // One field per line keeps names like "Bus pass" intact.
        outFile << names[i] << endl
                << categories[i] << endl
                << types[i] << endl
                << amounts[i] << endl;
    }
    outFile.close();
    if (outFile.fail()) {
        cout << "Error saving transactions." << endl;
        return;
    }
    cout << "Transactions saved successfully!" << endl;
}
