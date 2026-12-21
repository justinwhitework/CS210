// main.cpp
//
// Date: 11/28/2026
// Author: Justin White
//
// Academic Integrity Disclosure:
// This program was written by hand. All core logic and program architecture
// were authored independently. Generative AI was used strictly for inline
// autocompletion, syntax guidance, and code review. Traditional documentation
// sources, including SNHU CS-210 course materials, W3Schools, Microsoft Learn,
// and Stack Overflow, were referenced solely for language specification lookup.
//
// Purpose: Reads city names and Fahrenheit temperatures from a text file, 
// converts the temperatures to Celsius, and writes the results to a new text file.

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    // Declare input and output file stream objects
    ifstream inFS;
    ofstream outFS;

    // Variables to hold the city name and temperature values
    string cityName;
    int tempFahrenheit;
    double tempCelsius;

    // Open the input file for reading
    inFS.open("FahrenheitTemperature.txt");
    if (!inFS.is_open()) {
        cerr << "Error: Could not open FahrenheitTemperature.txt." << endl;
        return 1;
    }

    // Open the output file for writing
    outFS.open("CelsiusTemperature.txt");
    if (!outFS.is_open()) {
        cerr << "Error: Could not open CelsiusTemperature.txt." << endl;
        inFS.close();
        return 1;
    }

    // Read each city and Fahrenheit temperature pair until the end of the file
    while (inFS >> cityName >> tempFahrenheit) {
        // Convert Fahrenheit to Celsius using floating-point division (5.0 / 9.0)
        tempCelsius = (tempFahrenheit - 32) * (5.0 / 9.0);

        // Write the city name and converted Celsius temperature separated by a space
        outFS << cityName << " " << tempCelsius << endl;
    }

    // Close both files to release resources and flush the output buffer
    inFS.close();
    outFS.close();

    return 0;
}
