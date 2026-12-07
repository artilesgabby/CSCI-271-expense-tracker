#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
using namespace std;

// The same index in each array belongs to the same transaction.
const int CAPACITY = 100;
string names[CAPACITY], categories[CAPACITY], types[CAPACITY];
double amounts[CAPACITY];
int countUsed = 0;
const string DATA_FILE = "pennypilot_data.txt";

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
    enterDetails(countUsed);
    if (cin) countUsed++;
}

double totalFor(string type) {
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

void showMenu() {
    cout << "1 Add          2 List          3 Find by name\n"
         << "4 Update       5 Delete        6 Sort by amount\n"
         << "7 Category spotlight           8 Preview a purchase\n"
         << "0 Save and exit\n";
}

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
    for (int i = index; i < countUsed - 1; i++) {
        names[i] = names[i + 1];
        categories[i] = categories[i + 1];
        types[i] = types[i + 1];
        amounts[i] = amounts[i + 1];
    }
    countUsed--;
}

void swapTransactions(int i, int j) {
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

void loadFromFile(string filename) {
    ifstream file(filename);
    int i = 0;
    while (i < CAPACITY && getline(file, names[i]) && getline(file, categories[i])
           && getline(file, types[i]) && file >> amounts[i]) {
        file.ignore(10000, '\n');
        if (types[i] == "Income" || types[i] == "Expense") i++;
    }
    countUsed = i;
}

bool saveToFile() {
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
    bool demo = argc == 2 && string(argv[1]) == "--demo";
    loadFromFile(demo ? "examples.txt" : DATA_FILE);
    cout << fixed << setprecision(2);
    if (demo) cout << "Practice session. Changes last for this run only.\n";
    while (cin) {
        showDashboard();
        showMenu();
        string choice = readText("Choose: ");
        if (!cin || choice == "0") break;
        if (choice == "1") addTransaction();
        else if (choice == "2") displayTransactions();
        else if (choice == "3" || choice == "4" || choice == "5") {
            int index = searchByName(readText("Exact transaction name: "));
            if (index == -1) cout << "No matching transaction.\n";
            else if (choice == "3") printRow(index);
            else if (choice == "4") enterDetails(index);
            else deleteTransaction(index);
        } else if (choice == "6") sortByAmount();
        else if (choice == "7") categorySpotlight();
        else if (choice == "8") previewPurchase();
        else cout << "Choose a number from 0 to 8.\n";
    }
    if (!demo) {
        if (!saveToFile()) {
            cerr << "Could not save " << DATA_FILE << ".\n";
            return 1;
        }
        cout << "Transactions saved.\n";
    }
    return 0;
}
