// *********************************************************
// Program: marsheet_manager.h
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

#ifndef MARKSHEET_MANAGER_H
#define MARKSHEET_MANAGER_H

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include "Models.h"

using namespace std;

// Check whether a marksheet already exists
inline bool marksheetExists(
    const vector<Marksheet>& marksheets,
    const string& name)
{
    for (size_t i = 0; i < marksheets.size(); i++)
    {
        if (marksheets[i].name == name)
        {
            return true;
        }
    }

    return false;
}

// Create and store a new marksheet
inline bool createMarksheet(
    vector<Marksheet>& marksheets,
    const CreateMarksheetCommand& command,
    string& error)
{
    // Check empty marksheet name
    if (command.marksheetName.empty())
    {
        error = "Marksheet name cannot be empty.";
        return false;
    }

    // Check duplicate name
    if (marksheetExists(marksheets, command.marksheetName))
    {
        error = "Marksheet already exists: "
              + command.marksheetName;
        return false;
    }

    // Check number of columns
    if (command.columns.empty() || command.columns.size() > 10)
    {
        error = "A marksheet must contain between 1 and 10 columns.";
        return false;
    }

    // Validate column names and data types
    for (size_t i = 0; i < command.columns.size(); i++)
    {
        if (command.columns[i].name.empty())
        {
            error = "Column name cannot be empty.";
            return false;
        }

        if (command.columns[i].dataType != "str" &&
            command.columns[i].dataType != "int")
        {
            error = "Unsupported data type: "
                  + command.columns[i].dataType;
            return false;
        }

        // Check duplicate column names
        for (size_t j = 0; j < i; j++)
        {
            if (command.columns[i].name == command.columns[j].name)
            {
                error = "Duplicate column name: "
                      + command.columns[i].name;
                return false;
            }
        }
    }

    // Create a new marksheet
    Marksheet newMarksheet;

    newMarksheet.name = command.marksheetName;
    newMarksheet.columns = command.columns;
    newMarksheet.rows.clear();

    // Store marksheet
    marksheets.push_back(newMarksheet);

    return true;
}

// Display all marksheets
inline void displayMarksheets(
    const vector<Marksheet>& marksheets)
{
    cout << "\nAvailable Marksheets:" << endl;

    if (marksheets.empty())
    {
        cout << "No marksheets available." << endl;
        return;
    }

    for (size_t i = 0; i < marksheets.size(); i++)
    {
        cout << i + 1 << ". "
             << marksheets[i].name << endl;
    }
}

// Check whether a value is a valid integer
inline bool isValidInteger(const string& value)
{
    if (value.empty())
    {
        return false;
    }

    size_t pos = 0;

    // Allow positive or negative numbers
    if (value[0] == '-' || value[0] == '+')
    {
        pos++;
    }

    // A sign alone is not a valid integer
    if (pos == value.length())
    {
        return false;
    }

    for (; pos < value.length(); pos++)
    {
        if (!isdigit(static_cast<unsigned char>(value[pos])))
        {
            return false;
        }
    }

    return true;
}

// Insert a student record into a marksheet
inline bool insertRecord(
    vector<Marksheet>& marksheets,
    const InsertCommand& command,
    string& error)
{
    // Find the target marksheet
    size_t marksheetIndex = marksheets.size();

    for (size_t i = 0; i < marksheets.size(); i++)
    {
        if (marksheets[i].name == command.marksheetName)
        {
            marksheetIndex = i;
            break;
        }
    }

    // Check whether marksheet exists
    if (marksheetIndex == marksheets.size())
    {
        error = "Marksheet does not exist: "
              + command.marksheetName;
        return false;
    }

    Marksheet& target = marksheets[marksheetIndex];

    // Check number of values
    if (command.values.size() != target.columns.size())
    {
        error = "Number of values does not match number of columns.";
        return false;
    }

    // Validate data types
    for (size_t i = 0; i < command.values.size(); i++)
    {
        if (target.columns[i].dataType == "int")
        {
            if (!isValidInteger(command.values[i]))
            {
                error = "Invalid integer value for column: "
                      + target.columns[i].name;
                return false;
            }
        }
        else if (target.columns[i].dataType != "str")
        {
            error = "Unsupported column data type.";
            return false;
        }
    }

    // LOC uses a 1-based insertion position.
    // Valid positions are 1 to rows.size() + 1.
    if (command.location < 1 ||
        static_cast<size_t>(command.location) > target.rows.size() + 1)
    {
        error = "Invalid insertion location.";
        return false;
    }

    // Convert 1-based location to 0-based vector position
    size_t insertPosition =
        static_cast<size_t>(command.location - 1);

    target.rows.insert(
        target.rows.begin() + insertPosition,
        command.values
    );

    return true;
}

// Display a marksheet in screen CSV format
inline bool printMarksheet(
    const vector<Marksheet>& marksheets,
    const string& marksheetName,
    string& error)
{
    // Find marksheet
    size_t index = marksheets.size();

    for (size_t i = 0; i < marksheets.size(); i++)
    {
        if (marksheets[i].name == marksheetName)
        {
            index = i;
            break;
        }
    }

    // Check whether marksheet exists
    if (index == marksheets.size())
    {
        error = "Marksheet does not exist: " + marksheetName;
        return false;
    }

    const Marksheet& target = marksheets[index];

    // Display column letters
    cout << "-";

    for (size_t i = 0; i < target.columns.size(); i++)
    {
        cout << "," << static_cast<char>('A' + i);
    }

    cout << endl;

    // Display column names
    cout << "0";

    for (size_t i = 0; i < target.columns.size(); i++)
    {
        cout << "," << target.columns[i].name;
    }

    cout << endl;

    // Display student records
    for (size_t i = 0; i < target.rows.size(); i++)
    {
        cout << i + 1;

        for (size_t j = 0; j < target.rows[i].size(); j++)
        {
            cout << "," << target.rows[i][j];
        }

        cout << endl;
    }

    return true;
}

#endif
