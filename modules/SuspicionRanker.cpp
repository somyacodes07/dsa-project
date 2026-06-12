#include "SuspicionRanker.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <iomanip>

SuspicionRanker::SuspicionRanker() {
}

void SuspicionRanker::addSuspicionScore(const std::string& studentId, const std::string& name, int score) {
    SuspicionEntry entry;
    entry.studentId = studentId;
    entry.studentName = name;
    entry.suspicionScore = score;
    studentScores[studentId] = entry;
}

void SuspicionRanker::updateSuspicionScore(const std::string& studentId, int additionalScore, const std::string& reason) {
    if (studentScores.find(studentId) != studentScores.end()) {
        int oldScore = studentScores[studentId].suspicionScore;
        studentScores[studentId].suspicionScore += additionalScore;
        int newScore = studentScores[studentId].suspicionScore;

        std::cout << "  \033[33m↑ " << studentScores[studentId].studentName
                  << ": " << oldScore << " → " << newScore
                  << " (+" << additionalScore << " for " << reason << ")\033[0m" << std::endl;
    }
}

void SuspicionRanker::displayRanking() {
    Display::printSubHeader("Suspicion Ranking (Most Suspicious First)");

    std::priority_queue<SuspicionEntry> maxHeap;

    for (auto it = studentScores.begin(); it != studentScores.end(); it++) {
        maxHeap.push(it->second);
    }

    int rank = 1;
    std::cout << std::endl;

    while (!maxHeap.empty()) {
        SuspicionEntry entry = maxHeap.top();
        maxHeap.pop();

        std::string threatLevel;
        std::string color;

        if (entry.suspicionScore >= 80) {
            threatLevel = "CRITICAL";
            color = "\033[31m";
        } else if (entry.suspicionScore >= 50) {
            threatLevel = "HIGH";
            color = "\033[33m";
        } else if (entry.suspicionScore >= 25) {
            threatLevel = "MEDIUM";
            color = "\033[34m";
        } else {
            threatLevel = "LOW";
            color = "\033[32m";
        }

        std::string scoreBar = "";
        int barLength = entry.suspicionScore / 5;
        for (int i = 0; i < barLength; i++) {
            scoreBar += "█";
        }

        std::cout << "  " << color << "\033[1m"
                  << "#" << rank << " "
                  << std::left << std::setw(18) << entry.studentName
                  << " │ " << std::setw(6) << entry.studentId
                  << " │ Score: " << std::setw(3) << entry.suspicionScore
                  << " │ [" << threatLevel << "]"
                  << "\033[0m" << std::endl;
        std::cout << "     " << color << scoreBar << "\033[0m" << std::endl;

        rank++;
    }

    std::cout << std::endl;
}

SuspicionEntry SuspicionRanker::getMostSuspicious() {
    std::priority_queue<SuspicionEntry> maxHeap;

    for (auto it = studentScores.begin(); it != studentScores.end(); it++) {
        maxHeap.push(it->second);
    }

    return maxHeap.top();
}

int SuspicionRanker::getStudentCount() {
    return studentScores.size();
}

void SuspicionRanker::runDemo() {
    Display::printHeader("MODULE 5: Suspicion Ranking System (Max-Heap)");

    Display::printInfo("WHY MAX-HEAP (priority_queue)?");
    Display::printInfo("- O(1) access to the most suspicious student");
    Display::printInfo("- O(log n) insertion and extraction");
    Display::printInfo("- Efficient real-time ranking as scores update");
    Display::printInfo("- Natural ordering: highest suspicion = highest priority");
    Display::printSeparator();

    SuspicionRanker ranker;

    Display::printSubHeader("Step 1: Initial Suspicion Scores");

    ranker.addSuspicionScore("STU001", "Aarav Sharma", 15);
    Display::printSuccess("Added: Aarav Sharma → Score: 15");

    ranker.addSuspicionScore("STU002", "Priya Patel", 5);
    Display::printSuccess("Added: Priya Patel → Score: 5");

    ranker.addSuspicionScore("STU003", "Rahul Kumar", 30);
    Display::printSuccess("Added: Rahul Kumar → Score: 30");

    ranker.addSuspicionScore("STU004", "Sneha Gupta", 10);
    Display::printSuccess("Added: Sneha Gupta → Score: 10");

    ranker.addSuspicionScore("STU005", "Vikram Singh", 45);
    Display::printSuccess("Added: Vikram Singh → Score: 45");

    ranker.addSuspicionScore("STU006", "Ananya Reddy", 8);
    Display::printSuccess("Added: Ananya Reddy → Score: 8");

    Display::printSubHeader("Step 2: Initial Ranking");
    ranker.displayRanking();

    Display::printSubHeader("Step 3: Updating Scores Based on Anomalies");

    ranker.updateSuspicionScore("STU001", 25, "Tab switching 5 times");
    ranker.updateSuspicionScore("STU001", 20, "Banned word detected: 'cheating'");
    ranker.updateSuspicionScore("STU003", 30, "Multiple faces detected");
    ranker.updateSuspicionScore("STU002", 15, "Long inactivity period");
    ranker.updateSuspicionScore("STU004", 40, "Audio anomaly: conversation detected");
    ranker.updateSuspicionScore("STU005", 35, "Screen sharing detected");
    ranker.updateSuspicionScore("STU006", 5, "Minor tab switch");

    Display::printSubHeader("Step 4: Updated Ranking After Anomalies");
    ranker.displayRanking();

    Display::printSubHeader("Step 5: Most Suspicious Student");
    SuspicionEntry topSuspect = ranker.getMostSuspicious();
    Display::printError("HIGHEST THREAT: " + topSuspect.studentName +
                       " (ID: " + topSuspect.studentId +
                       ") — Score: " + std::to_string(topSuspect.suspicionScore));

    Display::printDoubleSeparator();
    Display::printSuccess("Suspicion Ranking Module Demo Complete");
    Display::printDoubleSeparator();
}

void SuspicionRanker::runInteractive() {
    Display::printHeader("MODULE 5: Suspicion Ranking System (Max-Heap)");
    Display::printInfo("Interactive Mode — Manage student suspicion scores");
    Display::printSeparator();

    SuspicionRanker ranker;

    ranker.addSuspicionScore("STU001", "Aarav Sharma", 15);
    ranker.addSuspicionScore("STU002", "Priya Patel", 5);
    ranker.addSuspicionScore("STU003", "Rahul Kumar", 30);
    ranker.addSuspicionScore("STU004", "Sneha Gupta", 10);
    Display::printSuccess("Pre-loaded 4 students with initial suspicion scores.");

    int choice = 0;
    std::string id, name, reason;
    int score;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Add a student with suspicion score",
            "Update suspicion score (add penalty)",
            "Display suspicion ranking",
            "Show most suspicious student",
            "Back to Main Menu"
        };
        Display::printMenu("Suspicion Ranker", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter Student ID (e.g. STU005): ";
            std::getline(std::cin, id);
            std::cout << "  Enter Student Name: ";
            std::getline(std::cin, name);
            std::cout << "  Enter initial suspicion score: ";
            std::cin >> score;
            ranker.addSuspicionScore(id, name, score);
            Display::printSuccess("Added: " + name + " with score " + std::to_string(score));

        } else if (choice == 2) {
            std::cin.ignore();
            std::cout << "  Enter Student ID to penalize: ";
            std::getline(std::cin, id);
            std::cout << "  Enter penalty points to add: ";
            std::cin >> score;
            std::cin.ignore();
            std::cout << "  Enter reason (e.g. Tab switching, Banned word): ";
            std::getline(std::cin, reason);
            ranker.updateSuspicionScore(id, score, reason);

        } else if (choice == 3) {
            ranker.displayRanking();

        } else if (choice == 4) {
            if (ranker.getStudentCount() == 0) {
                Display::printWarning("No students in the system.");
            } else {
                SuspicionEntry top = ranker.getMostSuspicious();
                Display::printError("HIGHEST THREAT: " + top.studentName +
                                   " (ID: " + top.studentId +
                                   ") - Score: " + std::to_string(top.suspicionScore));
            }

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}
