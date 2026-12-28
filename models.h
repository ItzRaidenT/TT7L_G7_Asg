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

#endif // MODELS_H