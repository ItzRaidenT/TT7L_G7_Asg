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