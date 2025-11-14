// This file contains the functionality for the data storage for a Boggle game.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#include <sstream>
#include "Boggle.h"
#include "random.h"
#include "shuffle.h"
#include "strlib.h"
#include <grid.h>
using namespace std;

static const string ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const int NUM_CUBES = 16;   // the number of cubes in the game
static const int CUBE_SIDES = 6;   // the number of sides on each cube
static string CUBES[NUM_CUBES] = {        // the letters on all 6 sides of every cube
   "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
   "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
   "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
   "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};

Boggle::Boggle(){
    board.resize(BOARD_SIZE, BOARD_SIZE);
    shuffleDice();
    shakeDice();
}


void Boggle::newGame() {
    shuffleDice();
    shakeDice();
    guessedWords.clear();
}


void Boggle::shuffleDice() {
    for (string die : CUBES) {
        dice.push_back(die);
    }
    shuffle(dice);
}


void Boggle::shakeDice() {

    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            string die = dice[y*BOARD_SIZE + x];
            board.set(y, x, die[randomInteger(0, CUBE_SIDES-1)]);
        }
    }
}


char Boggle::getCharAt(const int& y, const int& x) {
    return board.get(y, x);
}


bool Boggle::isInDict(const string& word) {
    return dict.contains(word);
}


bool Boggle::isGuessed(const string& word) {
    if (guessedWords.contains(toUpperCase(word))){
        return true;
    } else {
        return false;
    }
}


void Boggle::addWord(const string& word) {
    guessedWords.add(toUpperCase(word));
}


bool Boggle::wordIsOnBoard(const string& word){

    for (int y = 0; y < BOARD_SIZE; y++){
        for (int x = 0; x < BOARD_SIZE; x++){
            if (canFindLetter(y, x, word, 0)){  // Starting index is 0 since word[0] is the first letter
                return true;
            }
        }
    }
    return false;
}


bool Boggle::canFindLetter(const int& y, const int& x, const string& word, const unsigned& letterIndex){

    // Base-case
    if (letterIndex == word.length()){
        return true;    // letterIndex has surpassed the word's last letter's index --> The entire word has been matched!
    }

    // Filters
    if ((y < 0) || (BOARD_SIZE <= y) || (x < 0) || (BOARD_SIZE <= x)){  // Filter out-of-bounds
        return false;
    } else if (board.get(y, x) != word[letterIndex]){  // Filter incorrect letters
        return false;
    }

    //Recurse
    else{
        char origChar = board.get(y, x);    // Remember characer, then replace it with a 'mark'.
        board.set(y, x, '*');

        bool res = false;

        for (int j = y-1 ; j <= y+1 ; j++){
            for (int i = x-1 ; i <= x+1 ; i++){
                if (j != y || i != x){  // SOLVED BUG, was previously (j != 0 || i != 0) due to taking logic from previous lab. :,(
                    if (canFindLetter(j, i, word, letterIndex + 1)){
                        res = true;
                        break; // Avoid unneccessary looping
                    }
                }
            }
            if (res) {
                break;
            }
        }

        board.set(y, x, origChar);  // Unmark char
        return res;
    }
}


Set<string> Boggle::exhaust(){

    Set<string> res;

    for (int y = 0; y < BOARD_SIZE; y++){
        for (int x = 0; x < BOARD_SIZE; x++){
            Grid<bool> visited;
            visited.resize(BOARD_SIZE, BOARD_SIZE);
            string currentWord = "";
            findWords(y, x, currentWord, visited, res);
            }
        }

    return res;
}


void Boggle::findWords(const int& y, const int& x, string currentWord, Grid<bool>& visited, Set<string>& words){
    // Filters
    if ((y < 0) || (BOARD_SIZE <= y) || (x < 0) || (BOARD_SIZE <= x) || (visited.get(y, x) == true)){  // Filter out-of-bounds and visited
        return;
    } else if (!(dict.containsPrefix(currentWord))){  // Filter dead prefix
        return;
    }

    currentWord += board.get(y, x);
    visited.set(y, x, true);

    // Base-case
    if ((dict.contains(currentWord)) && (4 <= currentWord.length()) && (!words.contains(currentWord))){
        words.add(currentWord);
    }


    for (int j = y-1 ; j <= y+1 ; j++){
        for (int i = x-1 ; i <= x+1 ; i++){
            if (j != y || i != x){  // SOLVED BUG, was previously (j != 0 || i != 0) due to taking logic from previous lab. :,(
                findWords(j, i, currentWord, visited, words);
            }
        }
    }

    visited.set(y, x, false);   //Unmark
    currentWord.pop_back(); //Remove added char
}


Set<string> Boggle::getGuesses(){
    return guessedWords;
}


bool Boggle::setSpecBoard(const string& input){

    if (input.size() != 16) {
        return false;
    }

    for (char die : input) {
        if (ALPHABET.find(die) == string::npos) {
            return false;
        }
    }

    for (int y = 0; y < BOARD_SIZE; y++){
        for (int x = 0; x < BOARD_SIZE; x++){
            char letter = input.at(BOARD_SIZE*y + x);
            board.set(y, x, letter);
        }
    }
    return true;
}
