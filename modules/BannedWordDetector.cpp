#include "BannedWordDetector.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <sstream>

BannedWordDetector::BannedWordDetector() {
    root = new TrieNode();
    totalWords = 0;
}

BannedWordDetector::~BannedWordDetector() {
    deleteTrieRecursive(root);
}

void BannedWordDetector::deleteTrieRecursive(TrieNode* node) {
    if (node == nullptr) return;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        deleteTrieRecursive(node->children[i]);
    }
    delete node;
}

char BannedWordDetector::toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

std::string BannedWordDetector::toLowerString(const std::string& text) {
    std::string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        result[i] = toLowerChar(result[i]);
    }
    return result;
}

void BannedWordDetector::insertWord(const std::string& word) {
    std::string lowerWord = toLowerString(word);
    TrieNode* current = root;

    for (int i = 0; i < (int)lowerWord.size(); i++) {
        int index = lowerWord[i] - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) continue;

        if (current->children[index] == nullptr) {
            current->children[index] = new TrieNode();
        }
        current = current->children[index];
    }

    if (!current->isEndOfWord) {
        current->isEndOfWord = true;
        totalWords++;
    }
}

bool BannedWordDetector::searchWord(const std::string& word) {
    std::string lowerWord = toLowerString(word);
    TrieNode* current = root;

    for (int i = 0; i < (int)lowerWord.size(); i++) {
        int index = lowerWord[i] - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) return false;

        if (current->children[index] == nullptr) {
            return false;
        }
        current = current->children[index];
    }

    return current->isEndOfWord;
}

bool BannedWordDetector::startsWith(const std::string& prefix) {
    std::string lowerPrefix = toLowerString(prefix);
    TrieNode* current = root;

    for (int i = 0; i < (int)lowerPrefix.size(); i++) {
        int index = lowerPrefix[i] - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) return false;

        if (current->children[index] == nullptr) {
            return false;
        }
        current = current->children[index];
    }

    return true;
}

std::vector<std::string> BannedWordDetector::detectBannedWordsInText(const std::string& text) {
    std::vector<std::string> foundWords;
    std::string lowerText = toLowerString(text);
    std::istringstream stream(lowerText);
    std::string word;

    while (stream >> word) {
        std::string cleanWord = "";
        for (int i = 0; i < (int)word.size(); i++) {
            if (word[i] >= 'a' && word[i] <= 'z') {
                cleanWord += word[i];
            }
        }

        if (!cleanWord.empty() && searchWord(cleanWord)) {
            foundWords.push_back(cleanWord);
        }
    }

    return foundWords;
}

void BannedWordDetector::collectAllWords(TrieNode* node, std::string currentWord, std::vector<std::string>& words) {
    if (node == nullptr) return;

    if (node->isEndOfWord) {
        words.push_back(currentWord);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != nullptr) {
            char nextChar = 'a' + i;
            collectAllWords(node->children[i], currentWord + nextChar, words);
        }
    }
}

void BannedWordDetector::displayAllBannedWords() {
    std::vector<std::string> allWords;
    collectAllWords(root, "", allWords);

    Display::printSubHeader("All Banned Words in Trie");
    for (int i = 0; i < (int)allWords.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << allWords[i] << std::endl;
    }
    std::cout << std::endl;
    Display::printInfo("Total banned words: " + std::to_string(totalWords));
}

int BannedWordDetector::getTotalWords() {
    return totalWords;
}

void BannedWordDetector::runDemo() {
    Display::printHeader("MODULE 1: Banned Word Detection (Trie)");

    Display::printInfo("WHY TRIE?");
    Display::printInfo("- O(L) insertion and search where L = word length");
    Display::printInfo("- Supports prefix matching for partial typing detection");
    Display::printInfo("- Efficient storage for thousands of words with shared prefixes");
    Display::printSeparator();

    BannedWordDetector detector;

    Display::printSubHeader("Step 1: Inserting Banned Words");

    std::vector<std::string> bannedWords = {
        "cheat", "cheating", "answers", "google", "stackoverflow",
        "copy", "paste", "hack", "proxy", "bypass",
        "leaked", "solution", "shortcut", "unauthorized", "plagiarism",
        "collusion", "impersonation", "fabrication", "bribery", "smuggle"
    };

    for (int i = 0; i < (int)bannedWords.size(); i++) {
        detector.insertWord(bannedWords[i]);
        Display::printSuccess("Inserted: \"" + bannedWords[i] + "\"");
    }

    std::cout << std::endl;
    Display::printInfo("Total words inserted: " + std::to_string(detector.getTotalWords()));

    Display::printSubHeader("Step 2: Searching for Specific Words");

    std::vector<std::string> searchTerms = {"cheat", "exam", "google", "study", "proxy", "homework"};

    for (int i = 0; i < (int)searchTerms.size(); i++) {
        bool found = detector.searchWord(searchTerms[i]);
        if (found) {
            Display::printWarning("BANNED word detected: \"" + searchTerms[i] + "\"");
        } else {
            Display::printSuccess("Safe word: \"" + searchTerms[i] + "\"");
        }
    }

    Display::printSubHeader("Step 3: Prefix Detection (Partial Typing)");

    std::vector<std::string> prefixes = {"che", "goo", "stu", "pla", "hac"};

    for (int i = 0; i < (int)prefixes.size(); i++) {
        bool hasPrefix = detector.startsWith(prefixes[i]);
        if (hasPrefix) {
            Display::printWarning("Suspicious prefix detected: \"" + prefixes[i] + "...\"");
        } else {
            Display::printSuccess("No banned words start with: \"" + prefixes[i] + "\"");
        }
    }

    Display::printSubHeader("Step 4: Scanning Suspicious Text");

    std::string suspiciousText = "I need to google the answers and maybe copy from stackoverflow for the cheating shortcut";
    Display::printInfo("Scanning text: \"" + suspiciousText + "\"");
    std::cout << std::endl;

    std::vector<std::string> detected = detector.detectBannedWordsInText(suspiciousText);

    if (detected.empty()) {
        Display::printSuccess("No banned words found in text.");
    } else {
        Display::printError("ALERT: " + std::to_string(detected.size()) + " banned word(s) detected!");
        for (int i = 0; i < (int)detected.size(); i++) {
            Display::printWarning("  → \"" + detected[i] + "\"");
        }
    }

    Display::printSubHeader("Step 5: Display All Banned Words");
    detector.displayAllBannedWords();

    Display::printDoubleSeparator();
    Display::printSuccess("Banned Word Detection Module Demo Complete");
    Display::printDoubleSeparator();
}

void BannedWordDetector::runInteractive() {
    Display::printHeader("MODULE 1: Banned Word Detection (Trie)");
    Display::printInfo("Interactive Mode — You control the Trie");
    Display::printSeparator();

    BannedWordDetector detector;

    std::vector<std::string> preloaded = {"cheat", "cheating", "answers", "google", "copy", "paste", "hack", "proxy", "leaked", "plagiarism"};
    for (int i = 0; i < (int)preloaded.size(); i++) {
        detector.insertWord(preloaded[i]);
    }
    Display::printSuccess("Pre-loaded " + std::to_string(preloaded.size()) + " banned words into Trie.");

    int choice = 0;
    std::string input;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Insert a banned word",
            "Search for a word",
            "Check prefix (partial typing)",
            "Scan a sentence for banned words",
            "Display all banned words",
            "Back to Main Menu"
        };
        Display::printMenu("Banned Word Detector", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "  Enter word to ban: ";
            std::cin >> input;
            detector.insertWord(input);
            Display::printSuccess("\"" + input + "\" added to banned list.");
            Display::printInfo("Total banned words: " + std::to_string(detector.getTotalWords()));

        } else if (choice == 2) {
            std::cout << "  Enter word to search: ";
            std::cin >> input;
            bool found = detector.searchWord(input);
            if (found) {
                Display::printWarning("BANNED word detected: \"" + input + "\"");
            } else {
                Display::printSuccess("\"" + input + "\" is safe — not in banned list.");
            }

        } else if (choice == 3) {
            std::cout << "  Enter prefix to check: ";
            std::cin >> input;
            bool hasPrefix = detector.startsWith(input);
            if (hasPrefix) {
                Display::printWarning("Suspicious! Banned words starting with \"" + input + "\" exist.");
            } else {
                Display::printSuccess("No banned words start with \"" + input + "\".");
            }

        } else if (choice == 4) {
            std::cin.ignore();
            std::cout << "  Enter sentence to scan: ";
            std::getline(std::cin, input);
            std::vector<std::string> found = detector.detectBannedWordsInText(input);
            if (found.empty()) {
                Display::printSuccess("No banned words found in the text.");
            } else {
                Display::printError("ALERT: " + std::to_string(found.size()) + " banned word(s) detected!");
                for (int i = 0; i < (int)found.size(); i++) {
                    Display::printWarning("  -> \"" + found[i] + "\"");
                }
            }

        } else if (choice == 5) {
            detector.displayAllBannedWords();

        } else if (choice == 6) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}
