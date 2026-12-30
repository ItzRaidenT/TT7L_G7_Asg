// *********************************************************
// Program: TT7L_G07_main.cpp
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


#include <iostream>
#include <vector>
#include <string>
#include <exception>

#include "file_manager.h"
#include "command_processor.h"
#include "argument_parser.h"
#include "marksheet_manager.h"
#include "file_output.h"

using namespace std;

int main()
{
    try
    {
        const string inputFilename = "markbooks//fileInput.ms";

        // Read statements from input file
        vector<string> statements = readInputFile(inputFilename);

        // Initialize program data
        vector<Marksheet> marksheets;

        string outputFilename;
        bool outputFileCreated = false;

        // Create default markbook
        vector<Markbook> markbooks;

        Markbook defaultMarkbook;
        defaultMarkbook.name = "C://" + inputFilename;

        markbooks.push_back(defaultMarkbook);

        // Process each statement
        for (size_t i = 0; i < statements.size(); i++)
        {
            string statement = statements[i];

            CommandType type = identifyCommand(statement);

            // Display original command
            cout << "> " << trim(statement) << endl;

            // Save command if output file has already been created
            // CREATE FILE is handled separately below
            if (outputFileCreated && type != CommandType::CREATE_FILE)
            {
                string error;

                if (!writeOutputToFile(
                        "> " + trim(statement),
                        outputFilename,
                        error))
                {
                    cout << "Error: " << error << endl;
                }
            }

            // CREATE FILE
            if (type == CommandType::CREATE_FILE)
            {
                string filename;
                string error;

                if (parseCreateFile(statement, filename, error))
                {
                    if (createOutputFile(filename, error))
                    {
                        outputFilename = filename;
                        outputFileCreated = true;

                        // Save CREATE FILE command
                        if (!writeOutputToFile(
                                "> " + trim(statement),
                                outputFilename,
                                error))
                        {
                            cout << "Error: " << error << endl;
                        }
                    }
                    else
                    {
                        cout << "Error: " << error << endl;
                    }
                }
                else
                {
                    cout << "Error: " << error << endl;
                }
            }

            // MARKBOOKS
            else if (type == CommandType::MARKBOOKS)
            {
                for (size_t j = 0; j < markbooks.size(); j++)
                {
                    cout << markbooks[j].name << endl;

                    if (outputFileCreated)
                    {
                        string error;

                        if (!writeOutputToFile(
                                markbooks[j].name,
                                outputFilename,
                                error))
                        {
                            cout << "Error: " << error << endl;
                        }
                    }
                }
            }

            // MARKSHEETS
            else if (type == CommandType::MARKSHEETS)
            {
                for (size_t j = 0; j < marksheets.size(); j++)
                {
                    cout << marksheets[j].name << endl;

                    if (outputFileCreated)
                    {
                        string error;

                        if (!writeOutputToFile(
                                marksheets[j].name,
                                outputFilename,
                                error))
                        {
                            cout << "Error: " << error << endl;
                        }
                    }
                }
            }

            // CREATE MARKSHEET
            else if (type == CommandType::CREATE_MARKSHEET)
            {
                CreateMarksheetCommand result;
                string error;

                if (parseCreateMarksheet(statement, result, error))
                {
                    if (!createMarksheet(marksheets, result, error))
                    {
                        cout << "Error: " << error << endl;
                    }
                }
                else
                {
                    cout << "Error: " << error << endl;
                }
            }

            // INSERT INTO
            else if (type == CommandType::INSERT_INTO)
            {
                InsertCommand result;
                string error;

                if (parseInsert(statement, result, error))
                {
                    if (!insertRecord(marksheets, result, error))
                    {
                        cout << "Error: " << error << endl;
                    }
                }
                else
                {
                    cout << "Error: " << error << endl;
                }
            }

            // PRINT
            else if (type == CommandType::PRINT)
            {
                string marksheetName;
                string error;

                if (parsePrint(statement, marksheetName, error))
                {
                    // Check whether CREATE FILE was executed
                    if (!outputFileCreated)
                    {
                        cout << "Error: Output file has not been created."
                             << endl;
                        continue;
                    }

                    bool found = false;

                    for (size_t j = 0; j < marksheets.size(); j++)
                    {
                        if (marksheets[j].name == marksheetName)
                        {
                            found = true;

                            // Display marksheet on screen
                            if (printMarksheet(
                                    marksheets,
                                    marksheetName,
                                    error))
                            {
                                // Save CSV data into output file
                                if (!writeMarksheetToFile(
                                        marksheets[j],
                                        outputFilename,
                                        error))
                                {
                                    cout << "Error: " << error << endl;
                                }
                            }
                            else
                            {
                                cout << "Error: " << error << endl;
                            }

                            break;
                        }
                    }

                    if (!found)
                    {
                        cout << "Error: Marksheet not found." << endl;
                    }
                }
                else
                {
                    cout << "Error: " << error << endl;
                }
            }
        }
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

