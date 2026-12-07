// CSCI 271 - Financial Expense Tracker
// Team: Omar, Angelo, Gabriela, Laury

#include "PennyPilot.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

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
