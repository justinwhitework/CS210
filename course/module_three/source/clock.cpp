/*
 * clock.cpp
 *
 * Date: 11/15/2026
 * Author: Justin White
 *
 * Got the rubric slightly wrong the first time (clock_original.txt) so I rewrote it
 * 
 * Academic Integrity Disclosure:
 * This program was written by hand. All core logic and program architecture 
 * were authored independently. generative AI was used strictly for inline 
 * autocompletion and syntax guidance. Traditional documentation sources, 
 * including SNHU CS-210 course materials, W3Schools (Primary), Microsoft Learn, 
 * and Stack Overflow, were referenced solely for language specification lookup.
 *
 * Cited:
 * https://www.w3schools.com/cpp/cpp_enum.asp
 * https://www.w3schools.com/cpp/cpp_strings.asp
 */

#include <iostream>
#include <string>

using namespace std;

void TimeDisplay(int hour24, int minute, int second) {
    int hour12 = (hour24 % 12 == 0) ? 12 : (hour24 % 12);
    string period = (hour24 < 12 || hour24 == 24) ? "A M" : "P M";
    int hour24Display = hour24 % 24;

    cout << "**************************      **************************" << endl;
    cout << "*      12-Hour Clock     *      *      24-Hour Clock     *" << endl;
    cout << "*      "
         << (hour12 < 10 ? "0" : "") << hour12 << ":"
         << (minute < 10 ? "0" : "") << minute << ":"
         << (second < 10 ? "0" : "") << second << " " << period
         << "      *      *        "
         << (hour24Display < 10 ? "0" : "") << hour24Display << ":"
         << (minute < 10 ? "0" : "") << minute << ":"
         << (second < 10 ? "0" : "") << second
         << "        *" << endl;
    cout << "**************************      **************************" << endl;
}

void DisplayMenu() {
    cout << "**************************" << endl;
    cout << "* 1 - Add One Hour       *" << endl;
    cout << "* 2 - Add One Minute     *" << endl;
    cout << "* 3 - Add One Second     *" << endl;
    cout << "* 4 - Exit Program       *" << endl;
    cout << "**************************" << endl;
}

int ReadMenuChoice() {
    int choice = 0;
    while (true) {
        if (cin >> choice && choice >= 1 && choice <= 4) {
            return choice;
        }
        if (cin.eof()) {
            return 4;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Please enter 1-4: ";
    }
}

void AddHour(int& hour) {
    hour = (hour + 1) % 24;
}

void AddMinute(int& hour, int& minute) {
    minute++;
    if (minute >= 60) {
        minute = 0;
        AddHour(hour);
    }
}

void AddSecond(int& hour, int& minute, int& second) {
    second++;
    if (second >= 60) {
        second = 0;
        AddMinute(hour, minute);
    }
}

int main() {
    int hour = 0;
    int minute = 0;
    int second = 0;

    while (true) {
        TimeDisplay(hour, minute, second);
        DisplayMenu();

        int choice = ReadMenuChoice();
        if (choice == 1) {
            AddHour(hour);
        } else if (choice == 2) {
            AddMinute(hour, minute);
        } else if (choice == 3) {
            AddSecond(hour, minute, second);
        } else {
            break;
        }
    }

    return 0;
}