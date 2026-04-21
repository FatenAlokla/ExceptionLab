/*
 * Name: Faten Alokla
 * Date: 4/13/2026
 * Program: Exception Lab - Shape File Parser
 * Description: Main client program with exception handling for file, parse, and invalid arguments.
 * File: main.cpp
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <exception>
#include <limits>          // For std::numeric_limits

#include "GeometryUtils.h"
#include "Exceptions.h"
#include "FileUtils.h"





using namespace std;

int main() {
    cout << fixed << setprecision(2);

    string filename;
    ifstream file;
    int lineNumber = 0;

    // --- 1. File Opening with Exception Handling ---
    cout << "Enter filename: ";
    cin >> filename;

    try {
        openFileForReading(file, filename);
    }
    catch (const FileOpenException& e) {
        cerr << "File Open Error: " << e.what() << endl;
        return 1;   // Exit program because file cannot be opened
    }

    // --- 2. File Parsing Logic with Nested Exception Handling ---
    cout << "--- Processing Shapes ---" << endl;
    string shapeType;

    while (file >> shapeType) {
        lineNumber++;

        // Nested try-catch for each line
        try {
            if (shapeType == "square") {
                double side;
                file >> side;
                double area = calculateArea(side);
                cout << "Line " << lineNumber << ": Square Area: " << area << endl;
            }
            else if (shapeType == "rectangle") {
                double length, width;
                file >> length >> width;
                double area = calculateArea(length, width);
                cout << "Line " << lineNumber << ": Rectangle Area: " << area << endl;
            }
            else if (shapeType == "circle") {
                double radius;
                file >> radius;
                double area = calculateCircleArea(radius);
                cout << "Line " << lineNumber << ": Circle Area: " << area << endl;
            }
            else {
                // Throw ParseException for unknown shape
                throw ParseException("Unknown shape type: " + shapeType);
            }
        }
        catch (const ParseException& e) {
            cerr << "Line " << lineNumber << " Parse Error: " << e.what() << endl;
            // Skip the rest of the line to avoid reading garbage
            file.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        catch (const invalid_argument& e) {
            cerr << "Line " << lineNumber << " Invalid Argument: " << e.what() << endl;
            // Skip the rest of the line
            file.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        catch (const exception& e) {
            cerr << "Line " << lineNumber << " Unexpected Error: " << e.what() << endl;
            // Skip the rest of the line
            file.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // --- 3. Cleanup ---
    cout << "--- Processing Complete ---" << endl;
    file.close();

    return 0;
}