#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    string filePath;
    string line;
    string tag;
    string title;
    bool readingTag = false;
    bool readingTitle = false;
    int titleCount = 0;

    ifstream inputFile;
    ofstream outputFile;

    cout << "Enter the full path to the book catalog HTML file: ";
    getline(cin, filePath);

    inputFile.open(filePath);
    if (inputFile.fail()) {
        cout << "Could not open the catalog file.\n";
        return 1;
    }

    outputFile.open("titles.txt");
    if (outputFile.fail()) {
        cout << "Could not open the output file.\n";
        inputFile.close();
        return 1;
    }

    while (getline(inputFile, line)) {
        for (char character : line) {
            if (character == '<') {
                tag = "<";
                readingTag = true;
            } else if (readingTag) {
                tag += character;

                if (character == '>') {
                    readingTag = false;

                    if (tag == "<h2>") {
                        title.clear();
                        readingTitle = true;
                    } else if (tag == "</h2>" && readingTitle) {
                        readingTitle = false;

                        if (!title.empty()) {
                            cout << title << '\n';
                            outputFile << title << '\n';
                            ++titleCount;
                        }
                    }
                }
            } else if (readingTitle) {
                title += character;
            }
        }
    }

    inputFile.close();
    outputFile.close();

    cout << "Titles saved: " << titleCount << '\n';
    return 0;
}
