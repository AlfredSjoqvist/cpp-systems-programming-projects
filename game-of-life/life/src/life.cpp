// This file handles the game of life
// Namn:     Axel Nyström & Alfred Sjöqvist
// LiU-ID:   axeny840     & alfsj019

#include <iostream>
#include <fstream>
#include "grid.h"
#include "lifeutil.h"
#include <string>
using namespace std;

// Opens a file and populates the universe with cells
// according to the configuration found in the file.
void populateUniverse(Grid<char>& universe, string fileName) {

    fstream newfile;

    int height = 0;
    int width = 0;

    newfile.open(fileName, ios::in);
    if (newfile.is_open()) {
        string colonyLine;

        getline(newfile, colonyLine);
        height = stoi(colonyLine);

        getline(newfile, colonyLine);
        width = stoi(colonyLine);

        char cell = 'X';
        char dash = '-';

        universe.resize(height, width);

        for (int y = 0; y < height; ++y) {
            getline(newfile, colonyLine);

            for (int x = 0; x < width; ++x) {
                char ch = colonyLine[x];

                if (ch == cell) {
                    universe.set(y, x, cell);
                }

                if (ch == dash) {
                    universe.set(y, x, dash);
                }
            }

        }
        newfile.close();

    }
}

// Updates the display and prints out the
// current state of the cells in the universe.
void updateDisplay(const Grid<char>& universe) {
    string rowString = "";

    for (int y = 0; y < universe.numRows(); ++y) {
        for (int x = 0; x < universe.numCols(); ++x) {
            rowString.push_back(universe.get(y, x));
        }
        cout << rowString << endl;
        rowString = "";
    }
}

// Checks if a position is on or outside the universe.
bool isOnBoard(const Grid<char>& universe, int row, int column) {
    bool resRows = (row >= 0 && row < universe.numRows());
    bool resCol = (column >= 0 && column < universe.numCols());
    return (resRows && resCol);
}

// Returns the number of adjacent living cells to a position
int checkNeighbours(const Grid<char>& universe, int row, int column) {

    int sum = 0;
    char cell = 'X';

    for (int ny = -1; ny <= 1; ++ny) {
        for (int nx = -1; nx <= 1; ++nx) {
            if (ny != 0 || nx != 0) {
                if (isOnBoard(universe, row+ny, column+nx)
                        && universe.get(row+ny, column+nx) == cell) {
                    sum += 1;
                }
            }
        }
    }

    return sum;

}

// Calculates the state of the next generation of cells in the universe.
void advanceGeneration(Grid<char>& universe) {

    Grid<char> nextUniverse(universe.numRows(), universe.numCols());
    int neighbours = 0;
    char cell = 'X';
    char dash = '-';

    for (int y = 0; y < universe.numRows(); ++y) {
        for (int x = 0; x < universe.numCols(); ++x) {
            neighbours = checkNeighbours(universe, y, x);

            if (neighbours <= 1 || neighbours >= 4) {
                nextUniverse.set(y, x, dash);
            } else if (neighbours == 2) {
                nextUniverse.set(y, x, universe.get(y, x));
            } else if (neighbours == 3) {
                nextUniverse.set(y, x, cell);
            }
        }
    }

    universe = nextUniverse;
}

// The main loop of the game.
int main() {

    Grid<char> universe;
    string fileName = "mycolony.txt";
    string userInput = "";


    cout << "Welcome to the TDDD86 Game of Life," << endl;
    cout << "a simulation of the lifecycle of a bacteria colony." << endl;
    cout << "Cells (X) live and die by the following rules:" << endl;
    cout << "- A cell with 1 or fewer neighbours dies." << endl;
    cout << "- Locations with 2 neighbours remain stable." << endl;
    cout << "- Locations with 3 neighbours will create life." << endl;
    cout << "- A cell with 4 or more neighbours dies." << endl;
    cout << endl;
    cout << "Grid input file name? ";
    cin >> fileName;

    populateUniverse(universe, fileName);
    updateDisplay(universe);

    while(true) {
        cout << "a)nimate, t)ick, q)uit ";
        cin >> userInput;

        if (userInput == "t"){
            advanceGeneration(universe);
            updateDisplay(universe);
        } else if (userInput == "q"){
            break;
        } else if (userInput == "a"){
            while(true) {
                clearConsole();
                updateDisplay(universe);
                pause(100);
                advanceGeneration(universe);
            }
        }
    }

    cout << "Have a nice Life! "  << endl;

    return 0;
}

string openFile() {
    return "0";
}



