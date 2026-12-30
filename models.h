// *********************************************************
// Program: models.h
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

#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
using namespace std;

// Store information about one column
struct ColumnDefinition
{
    string name;
    string dataType;
};

// Store information about one marksheet
struct CreateMarksheetCommand
{
    string marksheetName;
    vector<ColumnDefinition> columns;
};

// Store INSERT INTO command
struct InsertCommand
{
    string marksheetName;
    int location;
    vector<string> values;
};

// Store information about one markbook
struct Markbook
{
    string name;
};

// Store a complete marksheet
struct Marksheet
{
    string name;
    vector<ColumnDefinition> columns;

    // Each row stores the values of one student
    vector<vector<string>> rows;
};

#endif
