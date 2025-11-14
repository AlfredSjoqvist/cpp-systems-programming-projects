// This file handles the functionality for the Huffman algorithm.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#include "encoding.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <set>
#include <vector>
using namespace std;

/*
 * Create a table for frequencies of different characters from the input stream.
 */
map<int, int> buildFrequencyTable(istream& input) {

    map<int, int> freqTable;

    while (!input.fail()) {         // Keep checking the input stream until it fails
        freqTable[input.get()] += 1;
    }

    freqTable.erase(-1);    // Remove the "-1" EOF value from the frequency table
    freqTable[PSEUDO_EOF] += 1; // Add our own PSEUDO_EOF value instead

    return freqTable;
}

/*
 * We had to make our own comparator because the provided one doesn't seem to work for some reason.
 */
struct HuffmanNodeComparator {
    bool operator()(const HuffmanNode* lhs, const HuffmanNode* rhs) const {
        return lhs->count > rhs->count;
    }
};

/*
 * Build a Huffman encoding tree structure from a table of characters with different frequencies.
 */
HuffmanNode* buildEncodingTree(const map<int, int> &freqTable) {

    priority_queue<HuffmanNode*, vector<HuffmanNode*>, HuffmanNodeComparator> charQueue;
    HuffmanNode* charNode;

    // Iterate through the frequency table map and put the contents in a queue ordered by frequency.
    for (auto it = freqTable.begin(); it != freqTable.end(); ++it) {
        charNode = new HuffmanNode(it->first, it->second);
        charQueue.push(charNode);
    }

    // Iterate through the character queue and build a Huffman Tree from it.
    while (charQueue.size() > 1) {

        HuffmanNode* firstNode = charQueue.top();
        charQueue.pop();

        HuffmanNode* secondNode = charQueue.top();
        charQueue.pop();

        // Combine the two first nodes and give them the same parent node with the combined value of the frequencies.
        HuffmanNode* parentNode = new HuffmanNode(NOT_A_CHAR, firstNode->count + secondNode->count, firstNode, secondNode);
        charQueue.push(parentNode);

    }

    return charQueue.top();
}

/*
 * Recursive function which creates an encoding map by traversing the Huffman Tree.
 */
map<int, string> buildEncodingMap(HuffmanNode* currentNode, map<int, string> encodingMap, string tail) {

    // If the current node has a right child and it has not been blocked, keep traversing down that branch.
    if (currentNode->zero != nullptr) {
        encodingMap = buildEncodingMap(currentNode->zero, encodingMap, tail + "0");
    }

    // If the current node has a left available child but not a right, traverse down that branch instead.
    if (currentNode->one != nullptr){
       encodingMap = buildEncodingMap(currentNode->one, encodingMap, tail + "1");
    }

    // If we have reached a node containing a character, add it to the map
    if (currentNode->character != NOT_A_CHAR) {
        encodingMap[currentNode->character] = tail;
    }

    return encodingMap;
    }

map<int, string> buildEncodingMap(HuffmanNode* encodingTree) {

    map<int, string> encodingMap;

    // First call creates an encoding map and a tracking string of already visited nodes.
    encodingMap = buildEncodingMap(encodingTree, encodingMap, "");

    return encodingMap;
}

/*
 * Helper function that writes a character to the output stream bit for bit.
 */
void writeChar(int asciiChar, const map<int, string> &encodingMap, obitstream& output) {

    auto it = encodingMap.find(asciiChar);

    if (it != encodingMap.end()) {

        for (char bitChar : it->second) {

            int bitInt = bitChar - 48; // 48 is the ASCII value of 0 and 49 is the ASCII value of 1, therefore this works.

            output.writeBit(bitInt);
        }
    }
}

/*
 * Go through the input stream and using the encoding map, write it to the output stream.
 */
void encodeData(istream& input, const map<int, string> &encodingMap, obitstream& output) {

    int asciiChar;

    while ((asciiChar = input.get()) != EOF) { // Check against EOF to handle end-of-file correctly

        writeChar(asciiChar, encodingMap, output);

    }

    writeChar(PSEUDO_EOF, encodingMap, output);
}

/*
 * Recursive function that traverses through the tree while iterating through an encoded message, writing the translation to the outout stream.
 */
void decodeData(ibitstream& input, HuffmanNode* currentNode, ostream& output, HuffmanNode* rootNode) {

    if ((currentNode->zero == nullptr) && (currentNode->one == nullptr)) {

        if (currentNode->character != PSEUDO_EOF) {
            output.put(currentNode->character);     // If a leaf node has been reached, write the corresponding character to the output stream.
            decodeData(input, rootNode, output, rootNode);  // Return to the top of the tree.
        }

    } else {
        int bitInt = input.readBit();   // Read the input stream bit for bit as an integer
        if (bitInt == 0) {           // If the node has at least a right child, traverse down that path
            decodeData(input, currentNode->zero, output, rootNode);
        } else if (bitInt == 1) {    // If the node instead only has a left child, traverse down that path instead.
            decodeData(input, currentNode->one, output, rootNode);
        }
    }
}

void decodeData(ibitstream& input, HuffmanNode* encodingTree, ostream& output) {

    // First function call distinguishes the root node from the current node and sends it further down.
    decodeData(input, encodingTree, output, encodingTree);

}

/*
 * Helper function that creates the header for the frequency table.
 */
void createHeader(obitstream& output, map<int, int> freqTable) {

    output.put(int(*"{"));  // Put a curly bracket to signify the start of the header
    for (auto it = freqTable.begin(); it != freqTable.end(); ++it) {  // Iterate through the frequency table

        // Go through the character value and write it to the output stream byte for byte
        for (char digit : to_string(int(it->first))) {
            output.put(int(digit));
        }

        // Put a delimeter before going through the frequency value
        output.put(int(*":"));

        // Go through the frequency value and write it to the output stream byte for byte
        for (char digit : to_string(int(it->second))) {
            output.put(int(digit));
        }
        // If it's not the end of the header, put a delimeter before going through the next
        if (it->first != PSEUDO_EOF) {
            output.put(int(*","));
            output.put(int(*" "));
        }
    }
    output.put(int(*"}")); // Put a curly bracket to signify the end of the header
}

/*
 * Helper function that resets the input stream.
 */
void resetInput(istream& input) {
    input.clear();
    input.seekg(0, ios::beg);
}

/*
 * Compresses the input stream according to the Huffman algorithm and writes the result to the output stream.
 */
void compress(istream& input, obitstream& output) {

    map<int, int> freqTable = buildFrequencyTable(input);

    resetInput(input);

    createHeader(output, freqTable);

    HuffmanNode* encodingTree = buildEncodingTree(freqTable);

    map<int, string> encodingMap = buildEncodingMap(encodingTree);

    encodeData(input, encodingMap, output);

    freeTree(encodingTree);
}

/*
 * Helper function that decodes the header of the input stream and returns it as a frequency table.
 */
map<int, int> decodeHeader(ibitstream& input) {

    map<int, int> freqTable;
    string charValue = "";
    string freqValue = "";
    char asciiChar;
    bool checkingChar = true;
    string digits = "1234567890";

    // Run the decoder until the "}" end of the header is reached
    while ((asciiChar = input.get()) != *"}") {

        // If the input byte is a digit, add it to its corresponding string value
        if (digits.find(asciiChar) != string::npos) {
            if (checkingChar) {
                charValue += asciiChar;
            } else {
                freqValue += asciiChar;
            }

        } else if (asciiChar == *":") {
            checkingChar = false;   // If the decoder reaches the : delimeter between the character and frequency value, switch to writing to the frequency value instead of the character value
        } else if (asciiChar == *",") {
            freqTable[stoi(charValue)] = stoi(freqValue);   // Add the frequency and character value as a pair in the frequency table map when the "," delimeter is reached
            charValue = "";
            freqValue = "";
            checkingChar = true;    // Switch back to writing to the character value.
        }
    }

    freqTable[stoi(charValue)] = stoi(freqValue);
    return freqTable;
}

/*
 * Reads the input stream and decompresses it from the Huffman encoding.
 */
void decompress(ibitstream& input, ostream& output) {

    map<int, int> freqTable = decodeHeader(input);

    HuffmanNode* encodingTree = buildEncodingTree(freqTable);

    decodeData(input, encodingTree, output);

    freeTree(encodingTree);
}

/*
 * Deletes the tree associated with the root that is sent in, kind of works like a destructor.
 */
void freeTree(HuffmanNode* node) {

    // If the node exists, traverse downward and delete it
    if (node != nullptr) {
        freeTree(node->zero);
        freeTree(node->one);

        delete node;
        node = nullptr;

    }
}
