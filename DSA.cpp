#include <iostream>
#include <fstream>
#include <cctype>
#include <string>

using namespace std;

class ReadWriteFile
{
private:
    string filename;
    char mode;
    ifstream fin;
    ofstream fout;

    int words = 0;
    int lines = 0;
    int spaces = 0;
    int characters = 0;

public:
    // Constructor
    ReadWriteFile(string fname, char m)
    {
        filename = fname;
        mode = m;

        if (mode == 'r')
        {
            fin.open(filename);
            if (!fin)
            {
                cout << "Error opening file for reading.\n";
            }
        }
        else if (mode == 'w')
        {
            fout.open(filename);
            if (!fout)
            {
                cout << "Error opening file for writing.\n";
            }
        }
        else
        {
            cout << "Invalid mode! Use 'r' or 'w'.\n";
        }
    }

    // Read file and display contents (CSV or text)
    void readFile()
    {
        if (!fin)
            return;

        char ch;
        bool inWord = false;

        while (fin.get(ch))   // getchar(ch) logic
        {
            cout << ch;

            characters++;

            if (ch == ' ')
                spaces++;

            if (ch == '\n')
                lines++;

            if (isalpha(ch))
            {
                if (!inWord)
                {
                    words++;
                    inWord = true;
                }
            }
            else
            {
                inWord = false;
            }
        }

        fin.close();
    }

    int getWords()
    {
        return words;
    }

    int getLines()
    {
        return lines + 1; // last line
    }

    int getSpaces()
    {
        return spaces;
    }

    int getCharaacters()
    {
        return characters;
    }

    // Write data to file
    void writeToFile()
    {
        if (!fout)
            return;

        string data;
        cout << "Enter text to write into file:\n";
        cin.ignore();
        getline(cin, data);

        fout << data << endl;
        fout.close();

        cout << "Data written successfully.\n";

        // Verify written content
        fin.open(filename);
        char ch;
        cout << "\nFile content after writing:\n";
        while (fin.get(ch))
        {
            cout << ch;
        }
        fin.close();
    }
};
