// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
// Study excerpt from ClearLedger.cpp. Compile ClearLedger.cpp to run the program.

// Presenter: Gabriela
// Reading and checking input and adding transactions

void addTransaction() {
    if (countUsed >= SIZE) {
        cout << "Transaction storage is full." << endl;
        return;
    }
    cout << "\n===== Add Transaction =====" << endl;
    if (!readDetails(countUsed)) {
        return;
    }
    countUsed++;
    cout << "Transaction added successfully!" << endl;
}

bool hasText(string line) {
    for (int i = 0; i < int(line.length()); i++) {
        if (line[i] != ' ' && line[i] != '\t') {
            return true;
        }
    }
    return false;
}

bool readDetails(int index) {
    string name;
    string category;
    string type;
    double amount;

    do {
        cout << "Enter transaction name: ";
        if (!getline(cin, name)) {
            return false;
        }
    } while (!hasText(name));

    do {
        cout << "Enter category: ";
        if (!getline(cin, category)) {
            return false;
        }
    } while (!hasText(category));

    do {
        cout << "Enter type (Income or Expense): ";
        if (!getline(cin, type)) {
            return false;
        }
    } while (type != "Income" && type != "Expense");

    while (true) {
        cout << "Enter amount: ";
        if (cin >> amount) {
            string restOfLine;
            getline(cin, restOfLine);
            if (amount > 0 && !hasText(restOfLine)) {
                break;
            }
        }
        else {
            if (cin.eof()) {
                return false;
            }
            // Clear the input error so the next read can discard the bad line.
            cin.clear();
            string invalidLine;
            getline(cin, invalidLine);
        }
        if (!cin) {
            return false;
        }
        cout << "Enter a positive number." << endl;
    }

    // Store all four fields only after the input is valid.
    names[index] = name;
    categories[index] = category;
    types[index] = type;
    amounts[index] = amount;
    return true;
}
