#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
using namespace std;

void test_function(void) {
    cout << "Testing..." << endl;
}


// Function 1
std::string joinWords(const std::string words[], int startIndex, int count) {
    std::string result;
    for (int i = startIndex; i < count; i++) {
        result = result + words[i];
        if (i < count - 1) {
            result = result + " ";
        }
    }
    return result;
}

// Function 2
int readWordsFromFile(std::string filename, std::string words[], int maxWords) {
    ifstream inFile;
    inFile.open(filename);

    int counter = 0;


    if (!inFile.is_open()) {
        cout << "ERROR MESSAGE: File not open" << endl;
        return -1;
    }

    while (true) { // (counter < maxWords && inFile >> words[counter]) {
        if (counter < maxWords) {
            if (inFile >> words[counter]) {
                cout << words[counter] << endl;
                counter++;
            }
            else {
                break;
            }
        }
        else {
            break;
        }
    }

    inFile.close();

    return counter - 1;
}

// Function 3
int buildMarkovChain(const std::string words[], int numWords, int order,
                     std::string prefixes[], std::string suffixes[],
                     int maxChainSize) {
    int counter = 0;
    for (int i = 0; i < numWords - order - 1; i++) {
        std::string prefix = joinWords(words, i, i + order);
        std::string suffix = words[i + order];

        prefixes[counter] = prefix;
        suffixes[counter] = suffix;

        counter++;

        if (counter == maxChainSize) {
            break;
        }
    }

    return counter;
}

// Function 4
std::string getRandomSuffix(const std::string prefixes[], const std::string suffixes[],
                            int chainSize, std::string currentPrefix) {

    int matchCount = 0;
    for (int i = 0; i < chainSize; i++) {
        
        if (prefixes[i] == currentPrefix) {
            matchCount++;
        }
    }

    if (matchCount == 0) {
        cout << "NO WORD FOUND" << endl;
        return "";
    }

    int pick = rand() % matchCount + 1;
    matchCount = 0;
    for (int i = 0; i < chainSize; i++) {
        if (prefixes[i] == currentPrefix) {
            matchCount++;
        }
        if (matchCount == pick) {
            return suffixes[i];
        }
    }

    return "";
}


// Function 5
std::string getRandomPrefix(const std::string prefixes[], int chainSize) {
    int index = rand() % chainSize;
    return prefixes[index];
}

// Function 6
std::string generateText(const std::string prefixes[], const std::string suffixes[],
                         int chainSize, int order, int numWords) {
    
    std::string prefix = getRandomPrefix(prefixes, chainSize);
    std::string result = prefix;

    for (int i = 0; i < numWords; i++) {
        prefix = getRandomSuffix(prefixes, suffixes, chainSize, prefix);
        result = result + " " + prefix;
    }
    return result;
}