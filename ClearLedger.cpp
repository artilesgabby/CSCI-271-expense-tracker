// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Function Prototypes
void showMenu(); // Displays the menu
void showDashboard(); // Calculates income, expenses and balance
void addTransaction(); // Stores a new transaction
void displayTransaction(); // Displays stored transactions
int searchByNAME(); // Finds a transaction by name
void updateTransaction(); // Edits an existing transaction
void deleteTransaction(); // Removes a transaction
void sortByAmount(); // Sorts transactions by amount
void saveToFile(); // Saves transactions to a file
void loadFromFile(string filename); // Loads transactions into the arrays
bool readDetails(int index); // Reads fields for an add or update
bool hasText(string line); // Checks that a line contains more than spaces

// Data Storage
const int SIZE = 100;
string names[SIZE];
string categories[SIZE];
string types[SIZE];
double amounts[SIZE];
int countUsed = 0;

// Presenter: Laury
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
