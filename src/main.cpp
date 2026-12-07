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

void showMenu() {
    cout << "1 Add          2 List          3 Find by name\n"
         << "4 Update       5 Delete        6 Sort by amount\n"
         << "7 Category spotlight           8 Preview a purchase\n"
         << "0 Save and exit\n";
}

static void loadFromFile(string filename) {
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
