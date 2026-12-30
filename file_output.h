// *********************************************************
// Program: file_output.h
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT7L
// Trimester: 2630
// Member_1: 262UC251J7| Brandon Tee Jun Wei | brandontee517@gmail.com | 017-766 6079
// Member_2: 262UC251NP| Hana Qaisara Binti Khairul Azwar | hanaq0608@gmail.com | 016-208 4487
// Member_3: 262UC2526C| Nurin Humaira Binti Mohd Fisal | nurinhumaira22007@gmail.com | 016-226 3611
// Member_4: 262UC253FW| Riona Loo Wen Wen | looriona@gmail.com | 018-261 9497
// *********************************************************
// Task Distribution
// Member_1: Main program development, program flow, overall testing and documentation.
// Member_2: Command processing, command identification, argument parsing and syntax validation.
// Member_3: File input/output management, statement reading and CSV file generation.
// Member_4: Marksheet management, student record insertion and data validation
// *********************************************************

#ifndef FILE_OUTPUT_H
#define FILE_OUTPUT_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Models.h"
using namespace std;

// Create an empty output file
bool createOutputFile(
    const string& filename,
    string& error)
{
    ofstream outputFile(filename.c_str());

    if (!outputFile.is_open())
    {
        error = "Unable to create output file: " + filename;
        return false;
    }

    outputFile.close();
    return true;
}

// Write marksheet data into CSV file
bool writeMarksheetToFile(
    const Marksheet& marksheet,
    const string& filename,
    string& error)
{
    ofstream outputFile(filename.c_str(), ios::app);

    if (!outputFile.is_open())
    {
        error = "Unable to create output file: " + filename;
        return false;
    }

    // Write column names
    for (size_t i = 0; i < marksheet.columns.size(); i++)
    {
        if (i > 0)
            outputFile << ",";

        outputFile << marksheet.columns[i].name;
    }

    outputFile << endl;

    // Write student records
    for (size_t i = 0; i < marksheet.rows.size(); i++)
    {
        for (size_t j = 0; j < marksheet.rows[i].size(); j++)
        {
            if (j > 0)
                outputFile << ",";

            outputFile << marksheet.rows[i][j];
        }

        outputFile << endl;
    }

    outputFile.close();

    return true;
}

// Write command and output text into file
bool writeOutputToFile(
    const string& content,
    const string& filename,
    string& error)
{
    ofstream outputFile(filename.c_str(), ios::app);

    if (!outputFile.is_open())
    {
        error = "Unable to open output file: " + filename;
        return false;
    }

    outputFile << content << endl;

    outputFile.close();
    return true;
}

#endif
