#include <iostream>
#include <ctime>
#include <cstdlib>
#include "markov.h"
using namespace std;

int main() {
    srand(time(0));

    int MAX_WORDS = 40;
    string WORDS[MAX_WORDS];

    int ORDER = 1;
    string PREFIXES[MAX_WORDS];
    string SUFFIXES[MAX_WORDS];
    int MAX_CHAIN_SIZE = 40;

    int numWordsInFile = readWordsFromFile("training_data.txt", WORDS, MAX_WORDS);
    int chainSize = buildMarkovChain(WORDS, numWordsInFile, ORDER, PREFIXES, SUFFIXES, MAX_CHAIN_SIZE);

    for (int i = 0; i < numWordsInFile; i++) {
        cout << "i = " << i << " Prefix: " << PREFIXES[i] << " Suffix: " << SUFFIXES[i] << endl;
        // cout << "Is Prefix equalt to ''" << (PREFIXES[i] == "") << endl;
    }

    for (int i = 0; i < 10; i++) {
        string random_word = getRandomSuffix(PREFIXES, SUFFIXES,
                            chainSize, "a");

        cout << "Random Generated Word: " << random_word << endl;
    }

    for (int i = 0; i < 10; i++) {
        string start_word = getRandomPrefix(PREFIXES, chainSize);
        
        cout << "Starting Word: " << start_word << endl;
    }

    // string test_words[5] = {"one", "two", "three", "four", "five"};
    // string result = joinWords(test_words, 0, 5);
    // cout << result << endl;

    return 0;
}

// int main() {
//     srand(time(0));
//     for (int i = 0; i < 100; i++) {
//         int random_integer = rand() % 10;
//         cout << random_integer << endl;
//     }
// }