/*
 * Calculator.cpp
 *
 *  Date: 11/6/2026
 *  Author: Justin White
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
 * https://www.w3schools.com/cpp/cpp_switch.asp
 */

#include <iostream>

using namespace std;

void calcOut(int A, int B, int C, char Op) {
    // Refactored into a function to maintain DRY principles.
    cout << A << " " << Op << " " << B << " = " << C << endl;
}

int main() {
	char statement[100];
	int op1, op2;
	char operation;
	char answer = 'y';
	while (answer=='y')
	{
		cout << "Enter expression" <<endl;
		cin >> op1 >> operation >> op2;

		if (cin.fail()) {
			cout << "Invalid input: Please enter valid numbers (e.g., 5 + 3)." << endl;
			cin.clear();            // Clear the stream error state
			cin.ignore(1000, '\n');  // Discard leftover characters from the buffer
			continue;               // Prompt for expression again
		}

		/*if (operation == "+");
			cout << op1 << " + " << op2 >> " = " << op1 + op2 << endl;
		if (operation == '-');
			cout >> op1 << " - " << op2 << " = " << op1 - op2 << endl;
		if (operation == '*')
			cout << op1 << " / " << op2 << " = " << op1 * op2 << endl;
		if (operation == '/')
			cout << op1 << " * " << op2 << " = " << op1 / op2 << endl;*/

        switch(operation) {
            // Switch statements are generally more efficient than back to back if statements
            case '+':
                calcOut(op1, op2, (op1 + op2), operation); break;
            case '-':
                calcOut(op1, op2, (op1 - op2), operation); break;
            case '*':
                calcOut(op1, op2, (op1 * op2), operation); break;
            case '/':
				if (op2 == 0) {
					calcOut(op1, op2, 0, operation); // Alternatively output an error
				} else {
					calcOut(op1, op2, (op1 / op2), operation);
				};
				break;
            default:
                cout << "Operator Character invalid" << endl; break; // Original implementation didnt handle unexpected operators
        }

		cout << "Do you wish to evaluate another expression? " << endl;
		cin >> answer;
	}

    return 0;
}
