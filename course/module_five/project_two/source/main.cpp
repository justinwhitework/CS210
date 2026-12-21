// main.cpp
//
// Date: 11/22/2026
// Author: Justin White
//
// Academic Integrity Disclosure:
// This program was written by hand. All core logic and program architecture
// were authored independently. Generative AI was used strictly for inline
// autocompletion, syntax guidance, and code review. Traditional documentation
// sources, including SNHU CS-210 course materials, W3Schools, Microsoft Learn,
// and Stack Overflow, were referenced solely for language specification lookup.

#include "types.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Asks the user for a decimal number (like $50.00 or 5%) and keeps asking
// until they enter a valid positive number, then returns that number.
double readPositiveDouble(const string& t_prompt, bool t_allowZero = false) {
    while (true) {
        cout << t_prompt;
        string input;
        if (!getline(cin, input)) {
            throw runtime_error("Input stream closed.");
        }

        try {
            size_t parsedChars = 0;
            double value = stod(input, &parsedChars);
            if (parsedChars != input.size()) {
                throw invalid_argument("Trailing characters.");
            }
            if (t_allowZero ? (value < 0.0) : (value <= 0.0)) {
                cout << "[Error] Value must be a positive number. Please try again." << endl;
                continue;
            }
            return value;
        } catch (const invalid_argument&) {
            cout << "[Error] Invalid input type. Please enter a numeric value." << endl;
        } catch (const out_of_range&) {
            cout << "[Error] Number is out of range. Please try again." << endl;
        }
    }
}

// Asks the user for a whole number (like 5 years) and keeps asking until
// they enter a valid positive whole number, then returns it.
int readPositiveInt(const string& t_prompt) {
    while (true) {
        cout << t_prompt;
        string input;
        if (!getline(cin, input)) {
            throw runtime_error("Input stream closed.");
        }

        try {
            size_t parsedChars = 0;
            int value = stoi(input, &parsedChars);
            if (parsedChars != input.size()) {
                throw invalid_argument("Trailing characters.");
            }
            if (value <= 0) {
                cout << "[Error] Value must be a positive integer. Please try again." << endl;
                continue;
            }
            return value;
        } catch (const invalid_argument&) {
            cout << "[Error] Invalid input type. Please enter a whole number." << endl;
        } catch (const out_of_range&) {
            cout << "[Error] Number is out of range. Please try again." << endl;
        }
    }
}

// Prints a pause message and waits for the user to press Enter before
// showing the investment tables.
void waitForKeyPress() {
    cout << "Press any key to continue . . ." << endl;
    string dummy;
    getline(cin, dummy);
}

// Runs the main program loop: collects the user's investment details,
// prints both year-end reports, and asks if they want to try new numbers.
int main() {
    char runAgain = 'y';

    while (runAgain == 'y' || runAgain == 'Y') {
        cout << "**********************************" << endl;
        cout << "********** Data Input ************" << endl;

        double initialInvestment = readPositiveDouble("Initial Investment Amount: ");
        double monthlyDeposit = readPositiveDouble("Monthly Deposit: ", true);
        double annualInterest = readPositiveDouble("Annual Interest: ");
        int numberOfYears = readPositiveInt("Number of years: ");

        cout << endl;
        cout << "**********************************" << endl;
        cout << "********** Data Input ************" << endl;
        cout << fixed << setprecision(2);
        cout << "Initial Investment Amount: $" << initialInvestment << endl;
        cout << "Monthly Deposit: $" << monthlyDeposit << endl;
        cout << "Annual Interest: %" << annualInterest << endl;
        cout << "Number of years: " << numberOfYears << endl;
        waitForKeyPress();
        cout << endl;

        InvestmentCalculator calculator(initialInvestment, monthlyDeposit,
                                        annualInterest, numberOfYears);
        calculator.displayReportWithoutDeposits();
        calculator.displayReportWithDeposits();

        cout << "Test new values? (y/n): ";
        string response;
        if (!getline(cin, response) || response.empty()) {
            break;
        }
        runAgain = response[0];
        cout << endl;
    }

    return 0;
}
