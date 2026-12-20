// Geenesh Acharya
// Activity 7-3 Project Three
// Purpose: Main driver file for the Corner Grocer application. Loads data, validates user menu input,
//          and directs execution flow according to menu choices.

#include "ItemTracker.h"

// Function prototype for menu input validation
int getValidatedMenuChoice();

// This function prompts for and validates user menu selections between 1 and 4.
int getValidatedMenuChoice() {
    int userMenuSelection{ 0 }; // Stores user's validated menu option
    bool isValidInput{ false }; // Controls validation loop

    while (!isValidInput) {
        cout << "Enter your choice (1-4): ";
        cin >> userMenuSelection;

        // Check for non-numeric input or choice outside valid range (1 through 4)
        if (cin.fail() || userMenuSelection < MENU_CHOICE_SEARCH_ITEM || userMenuSelection > MENU_CHOICE_EXIT) {
            cin.clear(); // Clear stream error flags
            cin.ignore(1000, '\n'); // Discard bad characters from buffer
            cout << "Invalid selection. Please enter a valid number between 1 and 4.\n\n";
        } // if
        else {
            isValidInput = true; // Input is valid
        } // else
    } // while

    return userMenuSelection; // Return validated choice
} // getValidatedMenuChoice

int main() {
    ItemTracker grocerTracker{}; // ItemTracker object to manage daily grocery records
    bool fileLoadedSuccessfully{ false }; // Flag tracking successful input file reading
    int userChoice{ 0 }; // Variable holding the user's current menu choice

    // Load daily transaction data and create frequency.dat backup file
    fileLoadedSuccessfully = grocerTracker.loadDataFile(DEFAULT_INPUT_FILE);

    // Terminate if input file is missing or cannot be opened
    if (!fileLoadedSuccessfully) {
        cout << "Application halted: Required input file was not found.\n";
        return 1;
    } // if

    // Main interactive program loop running until the user selects option 4 (Exit)
    while (userChoice != MENU_CHOICE_EXIT) {
        grocerTracker.printMenu();
        userChoice = getValidatedMenuChoice();

        // Branch execution based on validated menu selection
        if (userChoice == MENU_CHOICE_SEARCH_ITEM) {
            grocerTracker.processItemSearch();
        } // if
        else if (userChoice == MENU_CHOICE_PRINT_FREQUENCIES) {
            grocerTracker.printAllFrequencies();
        } // else if
        else if (userChoice == MENU_CHOICE_PRINT_HISTOGRAM) {
            grocerTracker.printHistogram();
        } // else if
        else if (userChoice == MENU_CHOICE_EXIT) {
            cout << "\nThank you for using the Corner Grocer Item Tracking System. Goodbye!\n";
        } // else if
    } // while

    return 0; // Return 0 indicating successful completion
} // main