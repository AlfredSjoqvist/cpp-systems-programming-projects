// This file handles the word chain algorithm.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <set>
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

// This method executes the algorithm for finding the path between the two words.
stack<string> findWordChain(string word1, string word2) {

    set<string> dict = readDict();
    set<string> visitedWords;

    //create an empty queue of stacks
    queue<stack<string>> wordChainLine;

    //create/add a stack containing {w1} to the queue
    stack<string> initPartChain;
    initPartChain.push(word1);
    wordChainLine.push(initPartChain);

    stack<string> partChain;
    string currentWord;

    //while the queue is not empty:
    while (!wordChainLine.empty()){

        //dequeue the partial-chain stack from the front of the queue
        partChain = wordChainLine.front();
        wordChainLine.pop();

        currentWord = partChain.top();

        if (currentWord == word2) {
            return partChain;
        } else {

            for (unsigned i = 0 ; i < currentWord.size() ; ++i) {
                for (char letter : ALPHABET) {

                    string newCurrentWord{currentWord};

                    newCurrentWord[i] = letter;

                    //motsvarar contains
                    if (dict.find(newCurrentWord) != dict.end()) {
                        if (!(visitedWords.find(newCurrentWord) != visitedWords.end())) {
                            visitedWords.insert(newCurrentWord);

                            //create a copy of the current chain stack
                            stack<string> partChainChild{partChain};

                            //put the neighbour word at the top of the copy stack
                            partChainChild.push(newCurrentWord);

                            //add the copy stack to the end of the queue
                            wordChainLine.push(partChainChild);
                        }
                    }

                }
            }
        }
    }

    return {};
}

// Main method
int main() {
    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;

    cout << "Please type two words: ";

    string word1;
    string word2;

    cin >> word1;
    cin >> word2;

    stack<string> wordChain = findWordChain(word1, word2);

    while (!wordChain.empty()) {
        cout << wordChain.top() << " ";
        wordChain.pop();
    }
    cout << endl;
    cout << "Have a nice day!" << endl;


    return 0;
}
