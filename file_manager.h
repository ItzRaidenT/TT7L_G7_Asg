#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

vector<string> readInputFile(const string& filename)
{
    vector<string> statements;

    ifstream inputFile(filename);

    if (!inputFile.is_open())
    {
        throw runtime_error("Error: Cannot open input file.");
    }

    string line;
    string currentStatement;

    while (getline(inputFile, line))
    {
        currentStatement += line + " ";

        // Check whether the statement ends with semicolon
        if (line.find(';') != string::npos)
        {
            statements.push_back(currentStatement);
            currentStatement.clear();
        }
    }

    inputFile.close();

    return statements;
}

#endif // FILE_MANAGER_H