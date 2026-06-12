#include <iostream>
#include <string>

#include "utils/DisplayHelper.h"
#include "modules/BannedWordDetector.h"
#include "modules/ActivityLogger.h"
#include "modules/MonitoringStreamProcessor.h"
#include "modules/IdentityVerifier.h"
#include "modules/SuspicionRanker.h"
#include "modules/NetworkMonitor.h"
#include "modules/ConnectionHealth.h"
#include "modules/GradingDistributor.h"

void displayMainMenu() {
    std::vector<std::string> options = {
        "Banned Word Detection        [Trie]",
        "Student Activity Logger      [Linked List]",
        "Live Monitoring Stream       [Queue]",
        "Student Identity Verification[Hash Map]",
        "Suspicion Ranking System     [Max-Heap]",
        "Student Network Monitoring   [Graph + BFS]",
        "Connection Health Monitoring [Dijkstra]",
        "Smart Grading Distributor    [Min-Heap]",
        "Run All Modules              [Complete Demo]",
        "Exit"
    };

    Display::printMenu("ExamGuard — Main Menu", options);
}

void runAllModules() {
    Display::printHeader("RUNNING COMPLETE EXAMGUARD DEMO");
    Display::printInfo("Demonstrating all 8 modules sequentially...");
    Display::printDoubleSeparator();

    BannedWordDetector::runDemo();
    ActivityLogger::runDemo();
    MonitoringStreamProcessor::runDemo();
    IdentityVerifier::runDemo();
    SuspicionRanker::runDemo();
    NetworkMonitor::runDemo();
    ConnectionHealth::runDemo();
    GradingDistributor::runDemo();

    Display::printHeader("ALL MODULES DEMO COMPLETE");
    Display::printSuccess("ExamGuard system demonstrated successfully!");
    Display::printInfo("8/8 modules executed without errors.");
    Display::printDoubleSeparator();
}

int main() {
    Display::printBanner();

    int choice = 0;

    while (true) {
        displayMainMenu();

        std::cout << "  \033[1m\033[37mEnter your choice (1-10): \033[0m";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            Display::printError("Invalid input. Please enter a number between 1 and 10.");
            continue;
        }

        switch (choice) {
            case 1:
                BannedWordDetector::runDemo();
                break;
            case 2:
                ActivityLogger::runDemo();
                break;
            case 3:
                MonitoringStreamProcessor::runDemo();
                break;
            case 4:
                IdentityVerifier::runDemo();
                break;
            case 5:
                SuspicionRanker::runDemo();
                break;
            case 6:
                NetworkMonitor::runDemo();
                break;
            case 7:
                ConnectionHealth::runDemo();
                break;
            case 8:
                GradingDistributor::runDemo();
                break;
            case 9:
                runAllModules();
                break;
            case 10:
                Display::printHeader("Goodbye!");
                Display::printSuccess("Thank you for using ExamGuard.");
                Display::printInfo("Online Exam Proctoring Anomaly Flag System v1.0");
                Display::printDoubleSeparator();
                return 0;
            default:
                Display::printError("Invalid choice. Please select 1-10.");
                break;
        }
    }

    return 0;
}
