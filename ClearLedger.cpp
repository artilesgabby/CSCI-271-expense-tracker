// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury
// Standalone edition. Regenerate with sh scripts/build-standalone.sh.
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

using namespace std;



constexpr int CAPACITY = 100;

// One index identifies the same transaction in all four arrays.
extern std::string names[CAPACITY];
extern std::string categories[CAPACITY];
extern std::string types[CAPACITY];
extern double amounts[CAPACITY];
extern int countUsed;

// input.cpp
std::string readText(std::string prompt);
double readAmount();
void enterDetails(int index);
void addTransaction();

// records.cpp
void printRow(int index);
void displayTransactions();
int searchByName(std::string name);
void deleteTransaction(int index);

// reports.cpp
void showDashboard();
void sortByAmount();


// main.cpp

// The same index in each array belongs to the same transaction.
string names[CAPACITY], categories[CAPACITY], types[CAPACITY];
double amounts[CAPACITY];
int countUsed = 0;
const string DATA_FILE = "pennypilot_data.txt";

static void showMenu() {
    cout << "\n===== Financial Expense Tracker =====\n"
         << "1. Show Dashboard\n"
         << "2. Add Transaction\n"
         << "3. Display Transactions\n"
         << "4. Search Transaction\n"
         << "5. Update Transaction\n"
         << "6. Delete Transaction\n"
         << "7. Sort by Amount\n"
         << "8. Save to File\n"
         << "9. Exit\n";
}

static void loadFromFile(string filename) {
    // The reader and writer share the same four-line record format.
    ifstream file(filename);
    int i = 0;
    while (i < CAPACITY && getline(file, names[i]) && getline(file, categories[i])
           && getline(file, types[i]) && file >> amounts[i]) {
        file.ignore(10000, '\n');
        if (types[i] == "Income" || types[i] == "Expense") i++;
    }
    countUsed = i;
}

static bool saveToFile() {
    // Finish writing the new copy before replacing the old one.
    string temporary = DATA_FILE + ".tmp";
    ofstream file(temporary);
    file << fixed << setprecision(2);
    for (int i = 0; i < countUsed; i++)
        file << names[i] << '\n' << categories[i] << '\n' << types[i] << '\n' << amounts[i] << '\n';
    file.close();
    return file && rename(temporary.c_str(), DATA_FILE.c_str()) == 0;
}

int main(int argc, char* argv[]) {
    const bool demo = argc == 2 && string(argv[1]) == "--demo";
    loadFromFile(demo ? "examples.txt" : DATA_FILE);
    cout << fixed << setprecision(2);
    if (demo) cout << "Practice session. Changes last for this run only.\n";

    while (cin) {
        showMenu();
        string choice = readText("Enter your choice: ");
        if (!cin || choice == "9") break;

        if (choice == "1") showDashboard();
        else if (choice == "2") addTransaction();
        else if (choice == "3") displayTransactions();
        else if (choice == "4" || choice == "5" || choice == "6") {
            // Find the record once, then act on that same index.
            int index = searchByName(readText("Exact transaction name: "));
            if (index == -1) cout << "Transaction not found.\n";
            else if (choice == "4") printRow(index);
            else if (choice == "5") enterDetails(index);
            else deleteTransaction(index);
        } else if (choice == "7") sortByAmount();
        else if (choice == "8") {
            if (demo) cout << "Demo changes are temporary.\n";
            else if (saveToFile()) cout << "Transactions saved successfully!\n";
            else cerr << "Could not save " << DATA_FILE << ".\n";
        } else {
            cout << "Choose a number from 1 to 9.\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}

// input.cpp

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

// records.cpp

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

// reports.cpp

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
