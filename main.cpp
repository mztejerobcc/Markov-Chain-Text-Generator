#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include "markov.h"
using namespace std;

int main() {
    srand(time(0));

    int MAX_WORDS = 100000;
    string PREFIXES[MAX_WORDS];
    string SUFFIXES[MAX_WORDS];

    // User inputs (default values)
    string fileName = "harry_potter_and_the_sorcerors_stone.txt";
    int ORDER = -1;
    int NUM_WORDS = -1;

    cout << "Enter the file name (Just press enter for default file): ";
    getline(cin, fileName);
    if (fileName == "") {
        cout << "Using default: 'harry_potter_and_the_sorcerors_stone.txt'" << endl;
        fileName = "harry_potter_and_the_sorcerors_stone.txt";
    }

    while (ORDER < 1 || ORDER > 3) {
        cout << "Enter the order (must be between 1 and 3): ";
        cin >> ORDER;
        if (ORDER < 1 || ORDER > 3) {
            cout << "ERROR: Order must be between 1 and 3 ." << endl;
        }
    }

    while (NUM_WORDS < ORDER) {
        cout << "Enter the number of words to generate: ";
        cin >> NUM_WORDS;
        if (NUM_WORDS < ORDER) {
            cout << "ERROR: Number of words must be greater or equal to the order." << endl;
        }
    }

    string WORDS[MAX_WORDS];

    int MAX_CHAIN_SIZE = readWordsFromFile(fileName, WORDS, MAX_WORDS);
    int chainSize = buildMarkovChain(WORDS, MAX_WORDS, ORDER, PREFIXES, SUFFIXES, MAX_CHAIN_SIZE);
    string finalString = generateText(PREFIXES, SUFFIXES, MAX_CHAIN_SIZE, ORDER, NUM_WORDS);

    cout << endl;
    cout << finalString << endl;

    return 0;
}