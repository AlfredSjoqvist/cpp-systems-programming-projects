// This file handles the game evilhangman. E2
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

// Fixa const på typ allt
// Bryt ut utr main
// fixa referens

#include <iostream>
#include <string> //Inkluderade includes
#include <fstream> //Egna includes
#include <string>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <cmath>

using namespace std;

const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";

// "Download" the dictionary.txt to a contatiner of the type 'set'.
set<string> readDict() {

    fstream newFile;
    string word;
    set<string> dict;

    newFile.open("dictionary.txt", ios::in);
    if (newFile.is_open()) {
        while (getline(newFile, word)) {
            dict.insert(word);
        }
    }
    newFile.close();

    return dict;

}


// Takes in a set of words and an integer for length and modifies the set so it only
// contains words of that length.
void initDict(set<string>& dict, const int wordLen){
    set<string> words;
    for (string word : dict){
        if ((int)word.size() == wordLen){
            words.insert(word);
        }
    }

    dict = words;
}


// Prints out the hangman board.
void displayBoard(const set<char>& guessedLetters, const int guessesLeft, const string currentWord) {

    cout << endl;
    cout << endl;
    cout << currentWord << endl;
    cout << endl;
    cout << endl;
    cout << "Already guessed letters: ";
    for (char letter : guessedLetters){
        cout << char(toupper(letter)) << " ";
    }
    cout << endl;
    cout << "Number of guesses left: " << guessesLeft << endl;
    cout << endl;
}


// Take in a list of words and a letter as input and modifies the set with
// so it only contains largest remaining word family.
void modifyDict(set<string>& dict, const char letter, const int wordLength, const int guessesLeft) {

    map<int, set<string>> wordFamilies;
    int index = 0;
    set<string> largestFamily = {};

    for (string word : dict) {

        for (int exp = 0; exp < wordLength ; ++exp) {
            if (word[exp] == letter) {
                index += pow(2, exp);
            }
        }
        wordFamilies[index].insert(word);
        index = 0;
    }

    // Check if any family has only one letter or less
    for (int i = 0; i < pow(2, wordLength); i++) {

        if (wordFamilies.count(i)){
    // E2------------
            if ((wordFamilies[i].size() > largestFamily.size()) && (log(i+1) / log(2) == floor(log(i+1) / log(2)))) {
                largestFamily = wordFamilies[i];
            }
        }
    }

    // E2------------
    // If no family has one letter or less, check the other families as well
    if (largestFamily.size() == 0) {
        for (int i = 0; i < pow(2, wordLength); i++) {

            if (wordFamilies.count(i)){
                largestFamily = wordFamilies[i];
            }
        }
    }

    // E1------------
    if ((guessesLeft == 1) && (wordFamilies.count(0) != 0)) {
        largestFamily = wordFamilies[0];
    }

    dict = largestFamily;
}


// Check if a word contains a letter.
bool checkIfContains (const string& currentWord, const char seekedLetter){
    bool contains = false;

    for (char letter : currentWord){
        if (letter == seekedLetter){
            contains = true;
        }
    }

    return contains;
}

// Method recieves input from user and returns desired word length.
int getWordLength(const set<string>& dict){
    int wordLength;
    bool wordLengthValid = false;

    while (!wordLengthValid){
        cout << "How many letters should the word contain?: ";
        cin >> wordLength;

        for(string word: dict) {
            if ((int)word.size() == wordLength){
                wordLengthValid = true;
                break;
            }
        }

        if (!wordLengthValid) {
            cout << "There are no words of that length, please choose another length. " << endl;
        }

    }
    return wordLength;
}

// Method recieves input from user and returns desired amount of guesses at game start.
int getGuessAmount(){
    int guessAmount;
    bool maxGuessesValid = false;

    while (!maxGuessesValid){
        cout << "How many guesses do you want?: ";
        cin >> guessAmount;

        if (guessAmount > 0) {
            maxGuessesValid = true;
        }

        if (!maxGuessesValid) {
            cout << "Please choose a whole number greater than zero. " << endl;
        }

    }
    return guessAmount;
}

// Method returns wether user wants to see remaining words or not.
bool getSeeRemainWordsPref(){
    char seeRemainingWordsInput;
    bool remainingWordsValid = false;
    bool res;

    while (!remainingWordsValid){
        cout << "Do you want to see the remaining words? Y/N: ";
        cin >> seeRemainingWordsInput;

        if (seeRemainingWordsInput == 'Y') {
            remainingWordsValid = true;
            res = true;

        } else if (seeRemainingWordsInput == 'N') {
            remainingWordsValid = true;
            res = false;
        } else{
            cout << "Please answer Y/N." << endl;
        }

    }
    return res;
}


// Method returns wether user wants to play again or not.
bool getPlayAgain(){
    char playAgainInput;
    bool playAgainValid = false;
    bool res = true;

    while (!playAgainValid){
        cout << "Do you wish to play again? Y/N: ";
        cin >> playAgainInput;

        if (playAgainInput == 'Y') {
            playAgainValid = true;
        } else if (playAgainInput == 'N') {
            cout << endl;
            cout << "Thanks for playing!" << endl;
            cout << endl;
            playAgainValid = true;
            res = false;
        } else{
            cout << "Please answer Y/N." << endl;
        }

    }
    return res;
}


void checkIfWin(const string& currentWord, string& tokenWord){
    if (!(checkIfContains(currentWord, '-'))){
        cout << endl;
        cout << "Congratulations! You correctly guessed the word: " << currentWord << endl;
        cout << endl;
    } else{
        cout << endl;
        cout << "You lost! " << endl;
        for (int i = 0 ; i < (int)tokenWord.size() ; i++){
            tokenWord[i] = toupper(tokenWord[i]);
        }
        cout << "The word was: " << tokenWord << endl;
        cout << endl;
    }
}



void gameLoop(set<string>& dict, int guessesLeft, bool seeRemainingWords, bool skipDisplay, set<char>& guessedLetters,
              string& currentWord, string& letterString, const int wordLength, string& tokenWord){

    while (guessesLeft > 0) {

        if (seeRemainingWords) {
            cout << "Remaining words: " << endl;
            for (string word : dict){
                cout << word << endl;
            }
        }

        if (!skipDisplay) {
        displayBoard(guessedLetters, guessesLeft, currentWord);
        }

        skipDisplay = false;

        //fix input limited to 1 character
        cout << "Guess a letter: ";
        cin >> letterString;
        cout << endl;

        char letter = letterString[0];
        letter = tolower(letter);

        if ((letterString.size() != 1) || (ALPHABET.find(letter) == string::npos) || (guessedLetters.find(letter) != guessedLetters.end())) {
            cout << "Invalid letter :(" << endl;
            cout << endl;
            skipDisplay = true;
            continue;
        } else {
            guessedLetters.insert(letter);
            modifyDict(dict, letter, wordLength, guessesLeft);
            tokenWord = *dict.begin();

            for (int i = 0 ; i < wordLength ; ++i) {
                if (tokenWord[i] == letter) {
                    currentWord[i] = toupper(letter);
                }
            }

            // Subtract guess?
            if (!(checkIfContains(currentWord, toupper(letter)))){
                guessesLeft -= 1;
            }
        }

        if (!(checkIfContains(currentWord, '-'))){
            cout << endl;
            cout << currentWord << endl;
            cout << endl;
            break;
        }
    }

}



// Main loop
int main() {

    bool restartValid = true;
    // Restart game loop
    while (restartValid){

        cout << "Welcome to Hangman." << endl;

        set<string> dict = readDict();
        set<char> guessedLetters;
        string currentWord;
        string tokenWord;   // Arbitrary (the first by default) word from remaining words to use when player loses.
        string letterString;

        bool skipDisplay = false; // This variable is edited during game to make prints less cluttered

        // Game settings initiation
        int wordLength = getWordLength(dict);               // Get desired word length
        int guessesLeft = getGuessAmount();                 // Get desired amount of guesses
        bool seeRemainingWords = getSeeRemainWordsPref();   // Get perference regarding displaying remaining possible words

        for (int i = 0; i < wordLength; i++){
            currentWord.append("-");
        }

        initDict(dict, wordLength); // (Only keep words of relevant length)


        // Hangman game loop. Runs until player is out of guesses or wins.
        gameLoop(dict, guessesLeft, seeRemainingWords, skipDisplay, guessedLetters,
                 currentWord, letterString, wordLength, tokenWord);

        // Check wether win or loss.
        checkIfWin(currentWord, tokenWord);

        // Play again?
        restartValid = getPlayAgain();

    }

    return 0;
}
