// main.cpp
//
// Date: 12/12/2026
// Author: Justin White
//
// Final Implementation :
// Tidied up version of the initial implementation,
// Better documentation, code organization, and the addition
// of the fuzzy string search feature.
//
// Academic Integrity Disclosure:
// This program was written by hand. All core logic and program architecture
// were authored independently. Generative AI was used strictly for inline
// autocompletion, syntax guidance, and code review. Traditional documentation
// sources, including SNHU CS-210 course materials, W3Schools, Microsoft Learn,
// and Stack Overflow, were referenced solely for language specification lookup.
//
// Specific citations listed above relevant snippets
//

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdint>
#include <cctype>
#include <vector>
#include <cmath>
#include <algorithm>

class GroceryTracker {
private:
    std::map<std::string, int> itemFrequencies;
    std::string inputFileName;
    std::string backupFileName;

    // Read item records from the input file and populate the frequency map
    bool loadInputFile() {
        std::ifstream inFS(inputFileName);
        if (!inFS.is_open()) {
            std::cerr << "Error: Could not open input file \"" << inputFileName << "\"." << std::endl;
            return false;
        }

        std::string item;
        while (inFS >> item) {
            itemFrequencies[item]++;
        }

        inFS.close();
        return true;
    }

    // Write item and count (pairs) to the backup file (frequency.dat)
    // https://www.w3schools.com/cpp/cpp_files.asp
    bool writeBackupFile() const {
        std::ofstream outFS(backupFileName);
        if (!outFS.is_open()) {
            std::cerr << "Error: Could not open backup file \"" << backupFileName << "\"." << std::endl;
            return false;
        }

        for (const auto& pair : itemFrequencies) {
            outFS << pair.first << " " << pair.second << std::endl;
        }

        if (!outFS) {
            std::cerr << "Error: Failed while writing to backup file \"" << backupFileName << "\"." << std::endl;
            outFS.close();
            return false;
        }

        outFS.close();
        return true;
    }

    // Display the menu options
    void displayMenu() const {
        std::cout << "\n===== Corner Grocer Item Tracker =====\n"
                  << "1. Look up an item's frequency\n"
                  << "2. Print all items and frequencies\n"
                  << "3. Print item frequency histogram\n"
                  << "4. Exit\n"
                  << "Enter your choice (1-4): ";
    }

    // Bitap fuzzy search: returns the minimum edit distance between pattern and text
    // Based on https://en.wikipedia.org/wiki/Bitap_algorithm
    // Referencing https://www.w3schools.com/c/c_bitwise_operators.php
    int bitapDistance(const std::string& text, const std::string& pattern) const {
        int m = static_cast<int>(pattern.size());
        if (m == 0 || m > 63) {
            return std::numeric_limits<int>::max();
        }

        uint64_t patternMask[256];
        for (int i = 0; i < 256; ++i) {
            patternMask[i] = ~0ULL;
        }
        for (int i = 0; i < m; ++i) {
            unsigned char ch = static_cast<unsigned char>(std::tolower(static_cast<unsigned char>(pattern[i])));
            patternMask[ch] &= ~(1ULL << i);
        }

        std::vector<uint64_t> R(m + 1, ~0ULL);
        uint64_t matchBit = 1ULL << (m - 1);
        int minErrors = m;

        for (char c : text) {
            unsigned char ch = static_cast<unsigned char>(std::tolower(static_cast<unsigned char>(c)));
            uint64_t oldRd1 = R[0];
            R[0] = (R[0] << 1) | patternMask[ch];

            for (int d = 1; d <= m; ++d) {
                uint64_t tmp = R[d];
                R[d] = ((R[d] << 1) | patternMask[ch]) & (oldRd1 << 1) & (R[d - 1] << 1) & oldRd1;
                oldRd1 = tmp;
            }

            for (int d = 0; d < minErrors; ++d) {
                if ((R[d] & matchBit) == 0) {
                    minErrors = d;
                    break;
                }
            }
        }
        return minErrors;
    }

    // Finds the closest matching item in itemFrequencies using Bitap
    std::string findClosestItem(const std::string& query) const {
        std::string bestMatch;
        int bestErrors = std::numeric_limits<int>::max();
        int bestLenDiff = std::numeric_limits<int>::max();

        for (const auto& pair : itemFrequencies) {
            int errors = std::min(bitapDistance(pair.first, query), bitapDistance(query, pair.first));
            int lenDiff = std::abs(static_cast<int>(pair.first.size()) - static_cast<int>(query.size()));

            if (errors < bestErrors || (errors == bestErrors && lenDiff < bestLenDiff)) {
                bestErrors = errors;
                bestLenDiff = lenDiff;
                bestMatch = pair.first;
            }
        }

        if (bestErrors <= std::max(1, static_cast<int>(query.size()) / 2)) {
            return bestMatch;
        }
        return "";
    }

    // Read and validate menu selection (1-4), clear invalid stream states
    // Referencing https://learn.microsoft.com/en-us/cpp/standard-library/basic-istream-class
    int getValidatedMenuChoice() const {
        int choice;
        while (true) {
            if (std::cin >> choice && choice >= 1 && choice <= 4) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            }

            std::cout << "Invalid input. Please enter a number between 1 and 4: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

public:
    GroceryTracker(const std::string& inputFile = "input.txt",
                   const std::string& backupFile = "frequency.dat")
        : inputFileName(inputFile), backupFileName(backupFile) {}

    // Load input data and creates the frequency.dat backup at startup
    bool initialize() {
        if (!loadInputFile()) {
            return false;
        }
        return writeBackupFile();
    }

    // Option 1: Prompt for an item name and display its frequency
    void printIndividualFrequency() const {
        std::string itemName;
        std::cout << "Enter the item name to look up: ";
        std::getline(std::cin, itemName);

        // Trim leading and trailing whitespace
        size_t first = itemName.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cout << "No item name entered." << std::endl;
            return;
        }
        size_t last = itemName.find_last_not_of(" \t\r\n");
        itemName = itemName.substr(first, last - first + 1);

        auto it = itemFrequencies.find(itemName);
        if (it != itemFrequencies.end()) {
            std::cout << it->first << " appears " << it->second << " time(s)." << std::endl;
        } else {
            std::string closest = findClosestItem(itemName);
            if (!closest.empty()) {
                std::cout << "item '" << itemName << "' not found, showing results for '" << closest << "'" << std::endl;
                std::cout << closest << " : " << itemFrequencies.at(closest) << std::endl;
            } else {
                std::cout << itemName << " was not found (0 times)." << std::endl;
            }
        }
    }

    // Option 2: Print every item paired with its numeric count
    // Referencing https://learn.microsoft.com/en-us/cpp/standard-library/iomanip-functions
    void printOverallFrequency() const {
        std::cout << "\n--- Item Frequencies ---\n";
        for (const auto& pair : itemFrequencies) {
            std::cout << std::left << std::setw(15) << pair.first << pair.second << std::endl;
        }
    }

    // Option 3: Print every item paired with a visual histogram of '*' characters
    void printHistogram() const {
        std::cout << "\n--- Item Frequency Histogram ---\n";
        for (const auto& pair : itemFrequencies) {
            std::cout << std::left << std::setw(15) << pair.first
                      << std::string(pair.second, '*') << std::endl;
        }
    }

    // Runs the main menu loop until the user chooses to exit
    void run() {
        int choice = 0;
        while (choice != 4) {
            displayMenu();
            choice = getValidatedMenuChoice();

            switch (choice) {
                case 1:
                    printIndividualFrequency();
                    break;
                case 2:
                    printOverallFrequency();
                    break;
                case 3:
                    printHistogram();
                    break;
                case 4:
                    std::cout << "Exiting program. Goodbye!" << std::endl;
                    break;
            }
        }
    }
};

int main() {
    GroceryTracker tracker;

    if (!tracker.initialize()) {
        return 1;
    }

    tracker.run();
    return 0;
}
