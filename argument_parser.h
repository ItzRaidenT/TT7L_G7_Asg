// *********************************************************
// Program: argument_parser.h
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

#ifndef ARGUMENT_PARSER_H
#define ARGUMENT_PARSER_H

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include "Models.h"
using namespace std;

// Skip spaces, tabs and newlines
void skipSpaces(const string& text, size_t& pos)
{
    while (pos < text.length() &&
           isspace(static_cast<unsigned char>(text[pos])))
    {
        pos++;
    }
}

// Read a string surrounded by double quotation marks
bool readQuotedString(
    const string& text,
    size_t& pos,
    string& result)
{
    skipSpaces(text, pos);

    if (pos >= text.length() || text[pos] != '"')
        return false;

    pos++;
    result.clear();

    while (pos < text.length())
    {
        char ch = text[pos];

        if (ch == '"')
        {
            pos++;
            return true;
        }

        if (ch == '\\' && pos + 1 < text.length())
        {
            pos++;
            result += text[pos];
            pos++;
        }
        else
        {
            result += ch;
            pos++;
        }
    }

    return false;
}

// Parse CREATE MARKSHEET statement
bool parseCreateMarksheet(
    const string& statement,
    CreateMarksheetCommand& result,
    string& error)
{
    size_t pos = 0;

    // Skip leading spaces
    skipSpaces(statement, pos);

    // Skip CREATE MARKSHEET keyword
    const string keyword = "CREATE MARKSHEET";

    if (statement.compare(pos, keyword.length(), keyword) != 0)
    {
        error = "Invalid CREATE MARKSHEET command.";
        return false;
    }

    pos += keyword.length();

    skipSpaces(statement, pos);

    // Read marksheet name
    size_t nameStart = pos;

    while (pos < statement.length() &&
           statement[pos] != '(' &&
           !isspace(static_cast<unsigned char>(statement[pos])))
    {
        pos++;
    }

    result.marksheetName = statement.substr(nameStart, pos - nameStart);

    if (result.marksheetName.empty())
    {
        error = "Missing marksheet name.";
        return false;
    }

    skipSpaces(statement, pos);

    // Expect (
    if (pos >= statement.length() || statement[pos] != '(')
    {
        error = "Expected '(' after marksheet name.";
        return false;
    }
    pos++;

    skipSpaces(statement, pos);

    // Expect {
    if (pos >= statement.length() || statement[pos] != '{')
    {
        error = "Expected '{' before column definitions.";
        return false;
    }
    pos++;

    // Read column definitions
    while (true)
    {
        skipSpaces(statement, pos);

        // Check for empty or completed column list
        if (pos < statement.length() && statement[pos] == '}')
        {
            pos++;
            break;
        }

        ColumnDefinition column;

        // Read column name
        if (!readQuotedString(statement, pos, column.name))
        {
            error = "Invalid column name.";
            return false;
        }

        skipSpaces(statement, pos);

        // Expect :
        if (pos >= statement.length() || statement[pos] != ':')
        {
            error = "Expected ':' after column name.";
            return false;
        }
        pos++;

        // Read data type
        if (!readQuotedString(statement, pos, column.dataType))
        {
            error = "Invalid column data type.";
            return false;
        }

        // Validate data type
        if (column.dataType != "str" && column.dataType != "int")
        {
            error = "Unsupported data type: " + column.dataType;
            return false;
        }

        result.columns.push_back(column);

        // Maximum 10 columns
        if (result.columns.size() > 10)
        {
            error = "A marksheet cannot have more than 10 columns.";
            return false;
        }

        skipSpaces(statement, pos);

        // Check separator
        if (pos < statement.length() && statement[pos] == ',')
        {
            pos++;
        }
        else if (pos < statement.length() && statement[pos] == '}')
        {
            pos++;
            break;
        }
        else
        {
            error = "Expected ',' or '}' after column definition.";
            return false;
        }
    }

    skipSpaces(statement, pos);

    // Expect )
    if (pos >= statement.length() || statement[pos] != ')')
    {
        error = "Expected ')' after column definitions.";
        return false;
    }
    pos++;

    skipSpaces(statement, pos);

    // Expect ;
    if (pos >= statement.length() || statement[pos] != ';')
    {
        error = "Expected ';' at the end of statement.";
        return false;
    }
    pos++;

    skipSpaces(statement, pos);

    if (pos != statement.length())
    {
        error = "Unexpected content after statement.";
        return false;
    }

    return true;
}

// Read an unquoted value, such as 85
bool readUnquotedValue(
    const string& text,
    size_t& pos,
    string& result)
{
    skipSpaces(text, pos);

    size_t start = pos;

    while (pos < text.length() &&
           text[pos] != ',' &&
           text[pos] != ']')
    {
        pos++;
    }

    result = trim(text.substr(start, pos - start));

    return !result.empty();
}

// Parse INSERT INTO statement
bool parseInsert(
    const string& statement,
    InsertCommand& result,
    string& error)
{
    size_t pos = 0;

    skipSpaces(statement, pos);

    // Check INSERT INTO keyword
    const string keyword = "INSERT INTO";

    if (statement.compare(pos, keyword.length(), keyword) != 0)
    {
        error = "Invalid INSERT INTO command.";
        return false;
    }

    pos += keyword.length();
    skipSpaces(statement, pos);

    // Read marksheet name
    size_t nameStart = pos;

    while (pos < statement.length() &&
           !isspace(static_cast<unsigned char>(statement[pos])))
    {
        pos++;
    }

    result.marksheetName =
        statement.substr(nameStart, pos - nameStart);

    if (result.marksheetName.empty())
    {
        error = "Missing marksheet name.";
        return false;
    }

    skipSpaces(statement, pos);

    // Expect LOC
    const string locKeyword = "LOC";

    if (statement.compare(pos, locKeyword.length(), locKeyword) != 0)
    {
        error = "Expected LOC after marksheet name.";
        return false;
    }

    pos += locKeyword.length();
    skipSpaces(statement, pos);

    // Read location number
    size_t locationStart = pos;

    while (pos < statement.length() &&
           isdigit(static_cast<unsigned char>(statement[pos])))
    {
        pos++;
    }

    if (locationStart == pos)
    {
        error = "Invalid location number.";
        return false;
    }

    try
    {
        result.location = stoi(
            statement.substr(locationStart, pos - locationStart));
    }
    catch (const exception&)
    {
        error = "Location number is out of range.";
        return false;
    }

    if (result.location < 1)
    {
        error = "Location must be at least 1.";
        return false;
    }

    skipSpaces(statement, pos);

    // Expect SET
    const string setKeyword = "SET";

    if (statement.compare(pos, setKeyword.length(), setKeyword) != 0)
    {
        error = "Expected SET after location.";
        return false;
    }

    pos += setKeyword.length();
    skipSpaces(statement, pos);

    // Expect [
    if (pos >= statement.length() || statement[pos] != '[')
    {
        error = "Expected '[' before values.";
        return false;
    }

    pos++;

    result.values.clear();

    // Read values
    while (true)
    {
        skipSpaces(statement, pos);

        if (pos >= statement.length())
        {
            error = "Missing closing ']'.";
            return false;
        }

        if (statement[pos] == ']')
        {
            pos++;
            break;
        }

        string value;

        if (statement[pos] == '"')
        {
            if (!readQuotedString(statement, pos, value))
            {
                error = "Invalid quoted value.";
                return false;
            }
        }
        else
        {
            if (!readUnquotedValue(statement, pos, value))
            {
                error = "Invalid value.";
                return false;
            }
        }

        result.values.push_back(value);

        skipSpaces(statement, pos);

        if (pos < statement.length() && statement[pos] == ',')
        {
            pos++;
        }
        else if (pos < statement.length() && statement[pos] == ']')
        {
            pos++;
            break;
        }
        else
        {
            error = "Expected ',' or ']' after value.";
            return false;
        }
    }

    skipSpaces(statement, pos);

    // Expect ;
    if (pos >= statement.length() || statement[pos] != ';')
    {
        error = "Expected ';' at the end of INSERT statement.";
        return false;
    }

    pos++;
    skipSpaces(statement, pos);

    if (pos != statement.length())
    {
        error = "Unexpected content after INSERT statement.";
        return false;
    }

    if (result.values.empty())
    {
        error = "INSERT must contain at least one value.";
        return false;
    }

    return true;
}

// Parse PRINT statement
bool parsePrint(
    const string& statement,
    string& marksheetName,
    string& error)
{
    size_t pos = 0;

    skipSpaces(statement, pos);

    // Check PRINT keyword
    const string keyword = "PRINT";

    if (statement.compare(pos, keyword.length(), keyword) != 0)
    {
        error = "Invalid PRINT command.";
        return false;
    }

    pos += keyword.length();
    skipSpaces(statement, pos);

    // Read marksheet name
    size_t nameStart = pos;

    while (pos < statement.length() &&
           statement[pos] != ';' &&
           !isspace(static_cast<unsigned char>(statement[pos])))
    {
        pos++;
    }

    marksheetName = statement.substr(
        nameStart, pos - nameStart
    );

    if (marksheetName.empty())
    {
        error = "Missing marksheet name.";
        return false;
    }

    skipSpaces(statement, pos);

    // Expect semicolon
    if (pos >= statement.length() || statement[pos] != ';')
    {
        error = "Expected ';' after PRINT statement.";
        return false;
    }

    pos++;
    skipSpaces(statement, pos);

    if (pos != statement.length())
    {
        error = "Unexpected content after PRINT statement.";
        return false;
    }

    return true;
}

// Parse CREATE FILE command
bool parseCreateFile(
    const string& statement,
    string& filename,
    string& error)
{
    string command = trim(statement);

    const string keyword = "CREATE FILE";

    if (command.find(keyword) != 0)
    {
        error = "Invalid CREATE FILE command.";
        return false;
    }

    filename = trim(command.substr(keyword.length()));

    // Remove ending semicolon
    if (!filename.empty() && filename[filename.length() - 1] == ';')
    {
        filename.erase(filename.length() - 1);
        filename = trim(filename);
    }

    if (filename.empty())
    {
        error = "Filename cannot be empty.";
        return false;
    }

    return true;
}

#endif
