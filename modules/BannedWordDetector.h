#ifndef BANNED_WORD_DETECTOR_H
#define BANNED_WORD_DETECTOR_H

#include <string>
#include <vector>
#include "../include/TrieNode.h"

class BannedWordDetector {
private:
    TrieNode* root;
    int totalWords;

    void collectAllWords(TrieNode* node, std::string currentWord, std::vector<std::string>& words);
    void deleteTrieRecursive(TrieNode* node);
    char toLowerChar(char c);
    std::string toLowerString(const std::string& text);

public:
    BannedWordDetector();
    ~BannedWordDetector();

    void insertWord(const std::string& word);
    bool searchWord(const std::string& word);
    bool startsWith(const std::string& prefix);
    std::vector<std::string> detectBannedWordsInText(const std::string& text);
    void displayAllBannedWords();
    int getTotalWords();

    static void runDemo();
    static void runInteractive();
};

#endif
