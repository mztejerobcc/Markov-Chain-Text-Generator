#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
using namespace std;

void test_function(void) {
    cout << "Testing..." << endl;
}

void splitPrefix(std::string wordArr[], std::string prefix, int order) {
    char currLetter;

    int i = 0;
    int spaceCount = 0;

    // Make sure word array is clear
    for (int i = 0; i < order;  i++) {
        wordArr[i] = "";
    }

    // Add characters from prefix to word array index until " " is found. Then go to next index.
    while (spaceCount < order && prefix[i]) {
        currLetter = prefix[i];

        if (currLetter == ' ') {
            spaceCount++;
        }

        else {
            wordArr[spaceCount] = wordArr[spaceCount] + currLetter;
        }

        i++;
    }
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
        cout << "ERROR MESSAGE: File not open. Check if file exists or has a different name." << endl;
        return -1;
    }

    while (counter < maxWords && inFile >> words[counter]) {
        counter++;
    }

    inFile.close();

    return counter;
}

// Function 3
int buildMarkovChain(const std::string words[], int numWords, int order,
                     std::string prefixes[], std::string suffixes[],
                     int maxChainSize) {
    int counter = 0;
    for (int i = 0; i < numWords - order; i++) {
        std::string prefix = joinWords(words, i, i + order);
        std::string suffix = words[i + order];

        prefixes[counter] = prefix;
        suffixes[counter] = suffix;

        counter++;

        if (counter == maxChainSize) {
            break;
        }
    }

    if (prefixes[0] == "" || suffixes[0] == "") {
        cout << "ERROR: Chain is empty." << endl;
        return -1;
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
     
    // Create a prefix array of size order and split the prefix words into the array
    std::string prefixArr[order];
    splitPrefix(prefixArr, prefix, order);

    for (int i = 0; i < numWords - order; i++) {
        string suffix = getRandomSuffix(prefixes, suffixes, chainSize, prefix);
        
        // Create new prefix and prefix array while no suffix is found.
        while (suffix == "") {
            prefix = getRandomPrefix(prefixes, chainSize);
            splitPrefix(prefixArr, prefix, order);
            suffix = getRandomSuffix(prefixes, suffixes, chainSize, prefix);
        }
        // Shift all words in prefix array except for the last left by one index
        for (int j = 0; j < order - 1; j++) {
            prefixArr[j] = prefixArr[j + 1];
        }

        // Make the last word in the prefix array the new suffix
        prefixArr[order - 1] = suffix;

        // Make the prefix string and uptade result
        prefix = joinWords(prefixArr, 0, order);
        result = result + " " + suffix;
    }
    return result;
}