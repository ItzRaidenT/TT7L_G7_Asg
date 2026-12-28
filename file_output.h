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

#endif
