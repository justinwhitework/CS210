Assignment Overview
Your program reads daily produce purchase records from CS210_Project_Three_Input_File (CS210_Project_Three_Input_File.txt), creates an automatic backup file named frequency.dat, and provides an interactive menu with four options:

Individual Frequency: Prompt for an item name and return how many times it appears.

Overall Frequency: Print every item paired with its numeric count.

Histogram: Print every item paired with a visual bar of characters (such as *) matching its count.

Exit: Quit the program cleanly.

Key implementation rules from the guidelines:

Use at least one C++ class with public and private sections.

Use a map (std::map) to store item frequencies (recommended in the guidelines).

Include clear in-line comments and consistent naming conventions, plus input validation for menu/user errors.

Submit a ZIP file of your Visual Studio project files (per the CS Visual Studio Export Tutorial) and a 1-page Word document (12-point sans-serif font like Calibri or Arial, double-spaced, 1-inch margins, APA citations if used, with supporting screenshots and AI usage guidelines / Shapiro Library guide acknowledgment if applicable).

Core Build Plan
Set up the project and class structure
Create GroceryTracker.h, GroceryTracker.cpp, and main.cpp in Visual Studio. Define a GroceryTracker class with a private std::map<std::string, int> (and private file/helper functions) and public methods for loading data, writing the backup file, running the menu, and handling each menu option.

Load input and write frequency.dat at startup
Open CS210_Project_Three_Input_File.txt with std::ifstream and verify the file opens properly. Read each item word, increment its count in the std::map, and immediately write all item-and-count pairs to frequency.dat using std::ofstream before showing the menu.

Implement Menu Option One (Individual Frequency)
Prompt the user for an item name, look it up in the std::map, and print its count (or handle missing/invalid input cleanly).

Implement Menu Options Two and Three (List & Histogram)
Loop through the std::map for Option Two to print each item and its numeric count. Loop through the same map for Option Three to print each item followed by repeated characters (such as *) equal to its count so the histogram always matches the numbers.

Implement Menu Option Four and input validation
Repeat the menu until the user enters 4 to exit. Guard menu selection against non-numeric or out-of-range inputs (1–4) by clearing stream error states and discarding invalid input so the program stays stable.

Add comments, test, and package deliverables
Add in-line comments and consistent variable/function names across your files. Run the program to verify frequency.dat and test all four menu options, capture screenshots of the outputs, write your 1-page Word document, and export your Visual Studio project as a ZIP file.