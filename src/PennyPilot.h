#ifndef PENNYPILOT_H
#define PENNYPILOT_H

#include <string>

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
void categorySpotlight();
void previewPurchase();

#endif
