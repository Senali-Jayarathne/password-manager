#include "password.h"
#include <iostream>
#include <vector>
#include <limits>

int main() {
    std::vector<PasswordEntry> entries;
    loadEntries(entries);

    int choice;

    while (true) {
        std::cout << "\n=== Password Manager ===\n";
        std::cout << "1. Add entry\n";
        std::cout << "2. List all sites\n";
        std::cout << "3. Search site\n";
        std::cout << "4. Delete entry\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 1) {
            addEntry(entries);
        } else if (choice == 2) {
            displayEntries(entries);
        } else if (choice == 3) {
            searchEntry(entries);
        } else if (choice == 4) {
            deleteEntry(entries);
        } else if (choice == 0) {
            saveEntries(entries);
            std::cout << "Saved. Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}