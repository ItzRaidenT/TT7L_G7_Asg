// *********************************************************
// Program: file_manager.h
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

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

vector<string> readInputFile(const string& filename)
{
    vector<string> statements;

    ifstream inputFile(filename);

    if (!inputFile.is_open())
    {
        throw runtime_error("Error: Cannot open input file.");
    }

    string currentStatement;

    char ch;
    bool inQuotes = false;
    bool escaped = false;

    while (inputFile.get(ch))
    {
        // Detect escaped characters inside quotation marks
        if (inQuotes && ch == '\\' && !escaped)
        {
            currentStatement += ch;
            escaped = true;
            continue;
        }

        // Detect quotation marks
        if (ch == '"' && !escaped)
        {
            inQuotes = !inQuotes;
        }

        escaped = false;

        // End statement only when semicolon is outside quotes
        if (ch == ';' && !inQuotes)
        {
            currentStatement += ch;

            statements.push_back(currentStatement);

            currentStatement.clear();
        }
        else
        {
            // Preserve newline characters
            if (ch == '\n')
            {
                currentStatement += '\n';
            }
            else if (ch != '\r')
            {
                currentStatement += ch;
            }
        }
    }

    inputFile.close();

    // Check for incomplete statements
    if (inQuotes)
    {
        throw runtime_error("Error: Unclosed quotation marks.");
    }

    if (!currentStatement.empty())
    {
        // Ignore whitespace-only remaining content
        if (currentStatement.find_first_not_of(" \t\r\n") != string::npos)
        {
            throw runtime_error(
                "Error: Missing semicolon at the end of a statement."
            );
        }
    }

    return statements;
}

#endif
