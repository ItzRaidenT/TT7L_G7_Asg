#include <iostream>
#include <fstream>
#include <string>
#include "file_manager.h"
using namespace std;

int main(int argc, char* argv[])
{
    try
    {
        // Check input filename
        if (argc != 2)
        {
            cout << "Usage: interpreter <input_file>" << endl;
            return 1;
        }

        string filename = argv[1];

        // Read statements from file
        vector<string> statements = readInputFile(filename);

        // Display statements
        cout << "===== Student Marksheet Interpreter =====" << endl;

        for (int i = 0; i < statements.size(); i++)
        {
            cout << "[" << i + 1 << "] ";
            cout << statements[i] << endl;
        }

        cout << "\nTotal statements: " << statements.size() << endl;
    }
    catch (const exception& e)
    {
        cerr << e.what() << endl;
        return 1;
    }

    return 0;
}