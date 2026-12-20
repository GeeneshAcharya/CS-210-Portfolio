// Geenesh Acharya
// Activity 7-3 Project Three
// Purpose: Implementation file containing all member functions of the ItemTracker class for
//          reading records, creating frequency.dat, searching items, and printing reports.

#include "ItemTracker.h"

// Default constructor initializing an empty ItemTracker object.
ItemTracker::ItemTracker() {
    m_itemFrequencies.clear();
} // ItemTracker

// This private helper converts a string to all lowercase characters for case-insensitive comparisons.
string ItemTracker::ToLowerCaseString(const string& sourceText) const {
    string lowercaseResult{ sourceText }; // Copy of source string to convert

    for (size_t charIndex{ 0 }; charIndex < lowercaseResult.length(); ++charIndex) {
        lowercaseResult.at(charIndex) = static_cast<char>(tolower(lowercaseResult.at(charIndex)));
    } // for

    return lowercaseResult; // Return lowercase copy
} // ToLowerCaseString

// This private helper standardizes an item string so the first letter is uppercase and remaining letters are lowercase.
string ItemTracker::CapitalizeFirstLetter(const string& sourceText) const {
    string capitalizedResult{ "" }; // Stores the capitalized string

    if (!sourceText.empty()) {
        capitalizedResult = sourceText;
        capitalizedResult.at(0) = static_cast<char>(toupper(capitalizedResult.at(0)));
        for (size_t charIndex{ 1 }; charIndex < capitalizedResult.length(); ++charIndex) {
            capitalizedResult.at(charIndex) = static_cast<char>(tolower(capitalizedResult.at(charIndex)));
        } // for
    } // if

    return capitalizedResult; // Return standardized capitalized string
} // CapitalizeFirstLetter

// This method opens the daily input file, counts item occurrences in the map, and calls createBackupFile immediately.
bool ItemTracker::loadDataFile(const string& inputFileName) {
    ifstream dailyRecordsFile; // Input file stream object for reading daily purchases
    string purchasedItem{ "" }; // Stores each item name read from the input file

    dailyRecordsFile.open(inputFileName);

    // Verify that the input file opened successfully
    if (!dailyRecordsFile.is_open()) {
        cout << "Error: Unable to open input file: " << inputFileName << endl;
        return false; // Return false indicating file loading failed
    } // if

    // Read every word from the input file and increment its frequency count in the map
    while (dailyRecordsFile >> purchasedItem) {
        purchasedItem = CapitalizeFirstLetter(purchasedItem); // Standardize item casing
        m_itemFrequencies[purchasedItem] = (m_itemFrequencies[purchasedItem] + 1); // Increment item counter
    } // while

    dailyRecordsFile.close(); // Close input file stream

    // Automatically create the backup data file (frequency.dat) at startup without user intervention
    createBackupFile(BACKUP_OUTPUT_FILE);

    return true; // Return true indicating successful file processing
} // loadDataFile

// This method writes all accumulated item names and their frequencies to the backup file (frequency.dat).
bool ItemTracker::createBackupFile(const string& backupFileName) const {
    ofstream backupDataFile; // Output file stream object for backing up accumulated data

    backupDataFile.open(backupFileName);

    // Verify that the output file opened successfully
    if (!backupDataFile.is_open()) {
        cout << "Error: Unable to create backup file: " << backupFileName << endl;
        return false; // Return false indicating backup failed
    } // if

    // Write each item and its frequency on a separate line
    for (const auto& itemPair : m_itemFrequencies) {
        backupDataFile << itemPair.first << " " << itemPair.second << '\n';
    } // for

    backupDataFile.close(); // Close backup file stream

    return true; // Return true indicating backup file created successfully
} // createBackupFile

// This method displays the formatted user interaction menu.
void ItemTracker::printMenu() const {
    cout << '\n';
    cout << string(MENU_BORDER_WIDTH, '=') << '\n';
    cout << string(15, ' ') << "CORNER GROCER TRACKER" << '\n';
    cout << string(MENU_BORDER_WIDTH, '=') << '\n';
    cout << "  1 - Search for an item's purchase frequency\n";
    cout << "  2 - Print purchase frequency of all items\n";
    cout << "  3 - Print purchase frequency histogram\n";
    cout << "  4 - Exit program\n";
    cout << string(MENU_BORDER_WIDTH, '-') << endl;
} // printMenu

// This method returns the frequency count for a given item name (case-insensitive).
int ItemTracker::getItemFrequency(const string& itemName) const {
    int itemOccurrenceCount{ 0 }; // Stores frequency count of matched item
    string targetLower{ ToLowerCaseString(itemName) }; // Lowercase search query

    for (const auto& itemPair : m_itemFrequencies) {
        if (ToLowerCaseString(itemPair.first) == targetLower) {
            itemOccurrenceCount = itemPair.second;
            break;
        } // if
    } // for

    return itemOccurrenceCount; // Return count (0 if not purchased)
} // getItemFrequency

// This method handles Menu Option One: prompts for an item, searches the records, and displays the frequency.
void ItemTracker::processItemSearch() const {
    string searchWord{ "" }; // Stores the item name input by the user
    int matchedFrequency{ 0 }; // Stores the resulting frequency

    cout << "Enter the item name you wish to look for: ";
    cin >> searchWord;

    matchedFrequency = getItemFrequency(searchWord);

    cout << '\n';
    if (matchedFrequency > 0) {
        cout << "Result: " << CapitalizeFirstLetter(searchWord) << " was purchased "
            << matchedFrequency << " time(s) today." << endl;
    } // if
    else {
        cout << "Result: " << CapitalizeFirstLetter(searchWord)
            << " was not purchased today (frequency: 0)." << endl;
    } // else
} // processItemSearch

// This method handles Menu Option Two: prints every item paired with its numeric frequency.
void ItemTracker::printAllFrequencies() const {
    cout << '\n';
    cout << string(35, '-') << '\n';
    cout << left << setw(TABLE_COLUMN_WIDTH) << "Item Name"
        << right << setw(15) << "Quantity Sold" << '\n';
    cout << string(35, '-') << '\n';

    // Output all item names and frequencies from the map
    for (const auto& itemPair : m_itemFrequencies) {
        cout << left << setw(TABLE_COLUMN_WIDTH) << itemPair.first
            << right << setw(15) << itemPair.second << '\n';
    } // for

    cout << string(35, '-') << endl;
} // printAllFrequencies

// This method handles Menu Option Three: prints every item paired with an asterisk text histogram.
void ItemTracker::printHistogram() const {
    cout << '\n';
    cout << string(45, '-') << '\n';
    cout << string(12, ' ') << "PURCHASE HISTOGRAM" << '\n';
    cout << string(45, '-') << '\n';

    // Output each item name followed by asterisks matching its frequency
    for (const auto& itemPair : m_itemFrequencies) {
        cout << left << setw(TABLE_COLUMN_WIDTH) << itemPair.first << " ";
        cout << string(static_cast<size_t>(itemPair.second), '*') << '\n';
    } // for

    cout << string(45, '-') << endl;
} // printHistogram