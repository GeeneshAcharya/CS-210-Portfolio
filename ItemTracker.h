// Geenesh Acharya
// Activity 7-3 Project Three
// Purpose: Header file defining the ItemTracker class for the Corner Grocer item tracking application.

#ifndef CORNER_GROCER_ITEM_TRACKER_H_
#define CORNER_GROCER_ITEM_TRACKER_H_

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>

using namespace std;

// Constants for file names and menu limits using UPPER_SNAKE_CASE
const string DEFAULT_INPUT_FILE{ "CS210_Project_Three_Input_File.txt" };
const string BACKUP_OUTPUT_FILE{ "frequency.dat" };
const int MENU_CHOICE_SEARCH_ITEM{ 1 };
const int MENU_CHOICE_PRINT_FREQUENCIES{ 2 };
const int MENU_CHOICE_PRINT_HISTOGRAM{ 3 };
const int MENU_CHOICE_EXIT{ 4 };
const int MENU_BORDER_WIDTH{ 55 };
const int TABLE_COLUMN_WIDTH{ 15 };

class ItemTracker {
public:
    // Default constructor
    ItemTracker();

    // Public interface methods using camelCase
    bool loadDataFile(const string& inputFileName);
    bool createBackupFile(const string& backupFileName) const;
    void printMenu() const;
    void processItemSearch() const;
    void printAllFrequencies() const;
    void printHistogram() const;
    int getItemFrequency(const string& itemName) const;

private:
    // Private member variable using m_ prefix per class standards
    map<string, int> m_itemFrequencies{}; // Stores item names as keys and purchased quantities as values

    // Private helper methods using PascalCase per class standards
    string ToLowerCaseString(const string& sourceText) const;
    string CapitalizeFirstLetter(const string& sourceText) const;
};

#endif // CORNER_GROCER_ITEM_TRACKER_H_