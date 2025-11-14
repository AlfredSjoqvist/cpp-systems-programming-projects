// This file handles the data storage for a Boggle game.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#ifndef _boggle_h
#define _boggle_h

#include <iostream>
#include <string>
#include <grid.h>
#include <lexicon.h>
#include <set.h>
#include <vector>
using namespace std;

class Boggle {
public:
    const string DICTIONARY_FILE = "EnglishWords.dat";
    const int MIN_WORD_LENGTH = 4;
    const int BOARD_SIZE = 4;

    Boggle();

    /*
     * Scramble the locations of the dice but not the side facing upwards.
     */
    void shuffleDice();

    /*
     * Scramble the sides of the dice facing upwards but not the locations.
     */
    void shakeDice();

    /*
     * Create a custom board from a 16 letter string with the rows being filled
     * out first from left to right and then the columns from the top to the bottom.
     * Returns a boolean because the caller does different things depending on
     * if the input is valid or not.
     */
    bool setSpecBoard(const string& input);

    /*
     * Add a word to the set of already guessed words.
     */
    void addWord(const string& word);

    /*
     * Reset the class members before a new game is started.
     */
    void newGame();

    /*
     * Get the character at the provided coordinate location.
     */
    char getCharAt(const int& y, const int& x);

    /*
     * Check if a given word has already been guessed.
     */
    bool isGuessed(const string&);

    /*
     * Check if a given word exists in the provided dictionary.
     */
    bool isInDict(const string&);

    /*
     * Check if a given word can be formed on the current board.
     */
    bool wordIsOnBoard(const string&);

    /*
     * "Top" of the recursion loop which finds all possible words on the board at the end.
     */
    Set<string> exhaust();

    /*
     * Fetch the set of already guessed words.
     */
    Set<string> getGuesses();

private:
    Grid<char> board;                           // The upwards-facing characters on the board in a grid.
    vector<string> dice;                        // Container for the dice in a certain order used for creating the board.
    Set<string> guessedWords;                   // Set for the words that have already been guessed.
    Lexicon dict = Lexicon(DICTIONARY_FILE);    // The provided dictionary saved in a "Lexicon"


    /*
     * Helper function for the word finder functions which searches for specific letters.
     */
    bool canFindLetter(const int& y, const int& x, const string& word, const unsigned& letterIndex);

    /*
     * Main body of the recursion loop which finds all possible words on the board at the end.
     */
    void findWords(const int& y, const int& x, string currentWord, Grid<bool>& visited, Set<string>& words);


};

#endif
