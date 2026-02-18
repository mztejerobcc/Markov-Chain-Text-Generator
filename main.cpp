#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include "markov.h"
using namespace std;

int main() {
    srand(time(0));

    // User inputs (initialized for now)
    // string fileName = "taylor-swift-all-lyrics.txt";
    string fileName = "training_data.txt";
    int ORDER = 1;
    int NUM_WORDS = 10;

    string WORDS[NUM_WORDS];

    int MAX_WORDS = 100;
    string PREFIXES[MAX_WORDS];
    string SUFFIXES[MAX_WORDS];

    int MAX_CHAIN_SIZE = readWordsFromFile(fileName, WORDS, MAX_WORDS);
    // int chainSize = buildMarkovChain(WORDS, MAX_WORDS, ORDER, PREFIXES, SUFFIXES, MAX_CHAIN_SIZE);

    // string finalString = generateText(PREFIXES, SUFFIXES, MAX_CHAIN_SIZE, ORDER, MAX_WORDS);

    // cout << finalString << endl;

    return 0;
}