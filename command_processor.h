// *********************************************************
// Program: command_processor.h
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

#ifndef COMMANDPROCESSOR_H
#define COMMANDPROCESSOR_H

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// All supported command types
enum class CommandType
{
    CREATE_FILE,
    MARKBOOKS,
    CREATE_MARKSHEET,
    MARKSHEETS,
    INSERT_INTO,
    PRINT,
    UPDATE,
    DROP_FROM,
    LEN,
    UNKNOWN
};


// Remove unnecessary spaces at both ends
string trim(const string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos)
    {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}


// Convert text to uppercase
string toUpperCase(string text)
{
    transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char ch)
        {
            return static_cast<char>(toupper(ch));
        }
    );

    return text;
}


// Check whether a command starts with a keyword
bool startsWithKeyword(
    const string& text,
    const string& keyword
)
{
    if (text.compare(0, keyword.length(), keyword) != 0)
    {
        return false;
    }

    if (text.length() == keyword.length())
    {
        return true;
    }

    char next = text[keyword.length()];

    return isspace(static_cast<unsigned char>(next))
           || next == ';';
}


// Identify the command type
CommandType identifyCommand(const string& statement)
{
    string command = toUpperCase(trim(statement));

    if (startsWithKeyword(command, "CREATE FILE"))
        return CommandType::CREATE_FILE;

    if (startsWithKeyword(command, "CREATE MARKSHEET"))
        return CommandType::CREATE_MARKSHEET;

    if (startsWithKeyword(command, "MARKBOOKS"))
        return CommandType::MARKBOOKS;

    if (startsWithKeyword(command, "MARKSHEETS"))
        return CommandType::MARKSHEETS;

    if (startsWithKeyword(command, "INSERT INTO"))
        return CommandType::INSERT_INTO;

    if (startsWithKeyword(command, "PRINT"))
        return CommandType::PRINT;

    if (startsWithKeyword(command, "UPDATE"))
        return CommandType::UPDATE;

    if (startsWithKeyword(command, "DROP FROM"))
        return CommandType::DROP_FROM;

    if (startsWithKeyword(command, "LEN"))
        return CommandType::LEN;

    return CommandType::UNKNOWN;
}


// Return a readable command name
string getCommandName(CommandType type)
{
    switch (type)
    {
        case CommandType::CREATE_FILE:
            return "CREATE FILE";

        case CommandType::MARKBOOKS:
            return "MARKBOOKS";

        case CommandType::CREATE_MARKSHEET:
            return "CREATE MARKSHEET";

        case CommandType::MARKSHEETS:
            return "MARKSHEETS";

        case CommandType::INSERT_INTO:
            return "INSERT INTO";

        case CommandType::PRINT:
            return "PRINT";

        case CommandType::UPDATE:
            return "UPDATE";

        case CommandType::DROP_FROM:
            return "DROP FROM";

        case CommandType::LEN:
            return "LEN";

        default:
            return "UNKNOWN";
    }
}

#endif
