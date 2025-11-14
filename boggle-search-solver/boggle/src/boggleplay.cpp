// This file handles the game loop for Boggle.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "Boggle.h"
#include "bogglemain.h"
#include "strlib.h"

/*
 * Display the dice on the board as upper case letters.
 */
void displayBoard(Boggle& boggle) {


    for (int y = 0; y < boggle.BOARD_SIZE; y++) {
        cout << endl;
        for (int x = 0; x < boggle.BOARD_SIZE; x++) {
        cout << " ";
        cout << boggle.getCharAt(y, x);
        }
    }
    cout << endl;
    cout << endl;
}

/*
 * The main loop of the game where you input guesses.
 */
void guessingLoop(Boggle& boggle) {

    string word;

    do  {
        cout << "Word: ";
        getline(cin, word);
        cout << endl;

        if (word.empty()){
            break;
        }


        if (word.length() < 4) {
            cout << "Word too short ;((" << endl;
        } else if (word.length() > 16) {
            cout << "Word too long D;" << endl;
        } else if (boggle.isGuessed(word)) {
            cout << "Word already guessed >:(" << endl;
        } else if (!boggle.isInDict(word)) {
            cout << "Word doesn't exist D:<" << endl;
        } else if (!boggle.wordIsOnBoard(toUpperCase(word))){
            cout << "Cannot form word on board :,(" << endl;
        } else {
            cout << "'" + toUpperCase(word) + "' correctly guessed! :D" << endl;
            boggle.addWord(word);
        }

        displayBoard(boggle);
    } while (true);
}

/*
 * Reset the game status and display the results when the game ends.
 */
void endGame(const Set<string> &playerGuesses, const Set<string> &allWords){

    int playerScore = 0;
    int computerScore = 0;
    Set<string> missedWords;

    for (string word : playerGuesses){
        playerScore += (word.length() -3 );     // 4-letter word = 1 pts, 5 letters = 2 pts...
    }

    for (string word : allWords){
        if (!playerGuesses.contains(word)){
            computerScore += 1;
            missedWords.add(word);
        }
    }

    if (playerScore >= computerScore){
        cout << endl;
        cout << "CONGRATULATIONS, YOU WON WITH " << playerScore << " POINTS!" << endl;
        cout << endl;
    } else{
        cout << endl;
        cout << "TOO BAD, YOU LOST WITH " << playerScore << " POINTS AGAINST THE COMPUTER'S " << computerScore << endl;
        cout << endl;
    }

    cout << endl;
    if (yesOrNo("WOULD YOU LIKE TO SEE MISSED WORDS (Y/N)? ")) {
        cout << missedWords << endl;
    }
    cout << endl;

}

/*
 * Helper function containing the dialog for custom board configuration.
 */
void askForSpecBoard(Boggle& boggle) {
    if (yesOrNo("WOULD YOU LIKE TO SET A CUSTOM DICE CONFIGURATION (Y/N)? ")) {
        string configuration;
        cout << "Input custom configuration here (exactly 16 letters): ";
        getline(cin, configuration);
        cout << endl;

        if (boggle.setSpecBoard(toUpperCase(configuration))) {
            cout << "Custom configuration successful!";
        } else {
            cout << "Invalid configuration, running with a random configuration instead!";
        }
    } else {
        cout << "Running game with random dice configuration! :)";
    }
    cout << endl;
}

/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle& boggle) {
    askForSpecBoard(boggle);
    displayBoard(boggle);
    guessingLoop(boggle); // Player turn
    endGame(boggle.getGuesses(), boggle.exhaust()); //Computers turn & results
    boggle.newGame();
}

/*
 * Erases all currently visible text from the output console.
 */
void clearConsole() {
#if defined(_WIN32) || defined(_WIN64)
    std::system("CLS");
#else
    // assume POSIX
    std::system("clear");
#endif
}
