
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

int main(int argc, char* argv[])
{
    try
    {
        // Step 1: Check command line arguments
        if (argc != 2)
        {
            cout << "Usage: interpreter <input_file>" << endl;
            return 1;
        }

        string inputFilename = argv[1];

        // Step 2: Read statements from input file
        vector<string> statements = readInputFile(inputFilename);

        // Step 3: Initialize program data
        vector<Marksheet> marksheets;

        string outputFilename;
        bool outputFileCreated = false;

        // Create default markbook
        vector<Markbook> markbooks;

        Markbook defaultMarkbook;
        defaultMarkbook.name = inputFilename;

        markbooks.push_back(defaultMarkbook);

        cout << "===== Student Marksheet Interpreter ====="
             << endl << endl;

        // Step 4: Process each statement
        for (size_t i = 0; i < statements.size(); i++)
        {
            string statement = statements[i];

            CommandType type = identifyCommand(statement);

            // Display original command
            cout << "> " << trim(statement) << endl;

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
                }
            }

            // MARKSHEETS
            else if (type == CommandType::MARKSHEETS)
            {
                for (size_t j = 0; j < marksheets.size(); j++)
                {
                    cout << marksheets[j].name << endl;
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
                    if (printMarksheet(marksheets, marksheetName, error))
                    {
                        if (outputFileCreated)
                        {
                            bool found = false;

                            for (size_t j = 0; j < marksheets.size(); j++)
                            {
                                if (marksheets[j].name == marksheetName)
                                {
                                    found = true;

                                    if (!writeMarksheetToFile(
                                            marksheets[j],
                                            outputFilename,
                                            error))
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
                            cout << "Error: Output file has not been created."
                                 << endl;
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
        }
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
