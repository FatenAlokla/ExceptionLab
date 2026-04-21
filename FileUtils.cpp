/*
* Name: Faten Alokla
 * Date: 4/13/2026
 * Program: Exception Lab - Shape File Parser
 * Description: Implements file opening with exception throwing
 * File: FileUtils.cpp
 */

#include "FileUtils.h"
#include "Exceptions.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void openFileForReading(std::ifstream& file, std::string initialFilename) {
    // trying to open file
    file.open(initialFilename);

    //  FileOpenException
    if (!file.is_open()) {
        throw FileOpenException("Failed to open file: " + initialFilename);
    }

    // if the file open
    cout << "File opened successfully: " << initialFilename << endl;
}