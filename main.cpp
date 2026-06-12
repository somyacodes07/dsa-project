#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream>

#include "utils/DisplayHelper.h"
#include "models/Admin.h"
#include "models/Student.h"
#include "models/MonitorEvent.h"
#include "models/Grader.h"
#include "modules/BannedWordDetector.h"
#include "modules/ActivityLogger.h"
#include "modules/MonitoringStreamProcessor.h"
#include "modules/IdentityVerifier.h"
#include "modules/SuspicionRanker.h"
#include "modules/NetworkMonitor.h"
#include "modules/ConnectionHealth.h"
#include "modules/GradingDistributor.h"

// Helper to get formatted local time as a string
std::string getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    std::stringstream ss;
    ss << std::put_time(localTime, "%H:%M:%S");
    return ss.str();
}

// Student Portal Simulation
void runStudentPortal(IdentityVerifier& verifier,
                      SuspicionRanker& ranker,
                      MonitoringStreamProcessor& stream,
                      ConnectionHealth& connection,
                      GradingDistributor& grading,
                      BannedWordDetector& bannedDetector) {
    int choice = 0;
    while (true) {
        std::vector<std::string> portalOptions = {
            "Log In with Student ID",
            "Register as a New Student",
            "Back to Main Menu"
        };
        Display::printMenu("Student Portal — Welcome", portalOptions);
        std::cout << "  \033[1mEnter choice (1-3): \033[0m";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            Display::printError("Invalid input. Please enter a number.");
            continue;
        }
        std::cin.ignore(10000, '\n'); // clear newline

        if (choice == 1) {
            std::string studentId;
            std::cout << "  Enter your Student ID or Registration Number: ";
            std::getline(std::cin, studentId);

            Student activeStudent;
            bool found = false;

            if (verifier.verifyByStudentId(studentId)) {
                activeStudent = verifier.getStudentById(studentId);
                found = true;
            } else if (verifier.verifyByRegistration(studentId)) {
                activeStudent = verifier.getStudentByRegistration(studentId);
                found = true;
            }

            if (!found) {
                Display::printError("Access Denied: Student not found in registration database!");
                continue;
            }

            Display::printSuccess("Authentication Successful! Welcome, " + activeStudent.name);
            Display::printInfo("Your exam session is now ACTIVE and being monitored by ExamGuard.");
            Display::printDoubleSeparator();

            ActivityLogger sessionLogger;
            sessionLogger.addActivity("Session Started", getCurrentTimestamp(), "Student logged into ExamGuard");

            while (true) {
                std::vector<std::string> sessionOptions = {
                    "Type Exam Answer (Restricted Text Entry)",
                    "Simulate Clipboard Paste (Copy-Paste Detector)",
                    "Simulate Tab Switch (Window Focus Loss)",
                    "Simulate Hardware Anomaly (Camera/Mic Offline)",
                    "View Active Session Status & Activity Log",
                    "Test Exam Server Network Connection Path",
                    "Submit Exam and End Session",
                    "Log Out without Submitting"
                };

                Display::printMenu("Exam Session: " + activeStudent.name + " (" + activeStudent.studentId + ")", sessionOptions);
                std::cout << "  \033[1mEnter session action (1-8): \033[0m";
                int sessionChoice = 0;
                std::cin >> sessionChoice;

                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    Display::printError("Invalid action choice.");
                    continue;
                }
                std::cin.ignore(10000, '\n');

                if (sessionChoice == 1) {
                    std::string answer;
                    std::cout << "\n  [QUESTION] Explain what a Stack is and its applications.\n";
                    std::cout << "  Your Answer: ";
                    std::getline(std::cin, answer);

                    std::vector<std::string> bannedFound = bannedDetector.detectBannedWordsInText(answer);
                    if (bannedFound.empty()) {
                        Display::printSuccess("Answer saved successfully. No anomalies detected.");
                        sessionLogger.addActivity("Answer Saved", getCurrentTimestamp(), "Typed answer for stack question");
                    } else {
                        Display::printError("ALERT: Restricted language detected in your answer!");
                        for (const std::string& word : bannedFound) {
                            Display::printWarning("  -> Flagged word: \"" + word + "\"");
                            sessionLogger.addActivity("Banned Word Warning", getCurrentTimestamp(), "Typed banned word: " + word);
                            ranker.updateSuspicionScore(activeStudent.studentId, 20, "Banned word: " + word);
                        }
                    }

                } else if (sessionChoice == 2) {
                    std::string pastedText;
                    std::cout << "  Paste text from clipboard: ";
                    std::getline(std::cin, pastedText);

                    std::vector<std::string> bannedFound = bannedDetector.detectBannedWordsInText(pastedText);
                    sessionLogger.addActivity("Clipboard Paste", getCurrentTimestamp(), "Pasted content of length " + std::to_string(pastedText.length()));
                    
                    if (bannedFound.empty()) {
                        Display::printSuccess("Text pasted. Clipboard action logged.");
                        ranker.updateSuspicionScore(activeStudent.studentId, 5, "Clipboard paste activity");
                    } else {
                        Display::printError("ALERT: Copy-paste cheating suspected!");
                        for (const std::string& word : bannedFound) {
                            Display::printWarning("  -> Flagged word in clipboard: \"" + word + "\"");
                            sessionLogger.addActivity("Clipboard Cheat Alert", getCurrentTimestamp(), "Pasted banned word: " + word);
                            ranker.updateSuspicionScore(activeStudent.studentId, 25, "Pasted banned word: " + word);
                        }
                    }

                } else if (sessionChoice == 3) {
                    Display::printWarning("[Simulated focus loss] Tab switched away from exam screen!");
                    sessionLogger.addActivity("Tab Switch Alert", getCurrentTimestamp(), "Window lost focus / browser tab switched");
                    ranker.updateSuspicionScore(activeStudent.studentId, 15, "Tab switch detected");

                } else if (sessionChoice == 4) {
                    std::vector<std::string> hwOptions = {
                        "Webcam Feed Offline",
                        "Microphone Signal Lost",
                        "Dual Display Detected"
                    };
                    Display::printMenu("Simulate Hardware Alert", hwOptions);
                    std::cout << "  Select anomaly (1-3): ";
                    int hwChoice = 0;
                    std::cin >> hwChoice;
                    std::cin.ignore(10000, '\n');

                    std::string eventType, details;
                    int severity = 0;

                    if (hwChoice == 1) {
                        eventType = "CAMERA_OFFLINE";
                        details = "Student " + activeStudent.name + " (" + activeStudent.studentId + ") video feed lost";
                        severity = 3;
                    } else if (hwChoice == 2) {
                        eventType = "MIC_OFFLINE";
                        details = "Student " + activeStudent.name + " (" + activeStudent.studentId + ") microphone signal lost";
                        severity = 2;
                    } else if (hwChoice == 3) {
                        eventType = "DUAL_MONITOR";
                        details = "Student " + activeStudent.name + " (" + activeStudent.studentId + ") external display connected";
                        severity = 3;
                    } else {
                        Display::printError("Invalid hardware choice.");
                        continue;
                    }

                    MonitorEvent event(eventType, getCurrentTimestamp(), details, severity);
                    stream.addEvent(event);
                    sessionLogger.addActivity("Hardware Anomaly", getCurrentTimestamp(), eventType + " detected");
                    ranker.updateSuspicionScore(activeStudent.studentId, severity * 15, eventType);
                    Display::printSuccess("Anomaly alert enqueued to Proctor Live Monitor Stream.");

                } else if (sessionChoice == 5) {
                    Display::printSubHeader("ACTIVE EXAM SESSION STATUS");
                    std::cout << "  Student Name:   " << activeStudent.name << std::endl;
                    std::cout << "  Student ID:     " << activeStudent.studentId << std::endl;
                    std::cout << "  Registration:   " << activeStudent.registrationNumber << std::endl;
                    std::cout << "  Email:          " << activeStudent.email << std::endl;
                    std::cout << "  Logged Action Count: " << sessionLogger.getActivityCount() << " events" << std::endl;
                    std::cout << "  Check-in Status: ACTIVE" << std::endl;
                    Display::printSeparator();
                    sessionLogger.displayTimeline();

                } else if (sessionChoice == 6) {
                    Display::printInfo("Testing network latency to central Exam Database...");
                    auto result = connection.findShortestPath("Student_Gateway", "Database");
                    int latency = result.first;
                    std::vector<std::string> path = result.second;

                    if (latency == -1) {
                        Display::printError("No network route found to Database server!");
                        sessionLogger.addActivity("Network Check Failed", getCurrentTimestamp(), "Route to database server offline");
                    } else {
                        std::string routeStr = "";
                        for (size_t i = 0; i < path.size(); i++) {
                            routeStr += path[i];
                            if (i < path.size() - 1) routeStr += " -> ";
                        }
                        Display::printSuccess("Connection Stable!");
                        Display::printInfo("  Path:    " + routeStr);
                        Display::printInfo("  Latency: " + std::to_string(latency) + " ms");
                        sessionLogger.addActivity("Network Check Passed", getCurrentTimestamp(), "Latency: " + std::to_string(latency) + "ms");
                    }

                } else if (sessionChoice == 7) {
                    Display::printHeader("SUBMITTING EXAM");
                    std::string examId = "EXAM_" + activeStudent.studentId;
                    grading.assignExam(examId, activeStudent.name);
                    sessionLogger.addActivity("Exam Submitted", getCurrentTimestamp(), "Exam ID " + examId + " uploaded successfully");
                    Display::printSuccess("Exam submitted successfully!");
                    Display::printInfo("Closing exam session. Thank you.");
                    break;

                } else if (sessionChoice == 8) {
                    Display::printWarning("Logging out. Note: Your exam is NOT submitted!");
                    sessionLogger.addActivity("Session Terminated", getCurrentTimestamp(), "Logged out without submission");
                    break;
                } else {
                    Display::printError("Invalid session action.");
                }
            }

        } else if (choice == 2) {
            std::string regName, regId, regNum, regEmail;
            std::cout << "  Enter Full Name: ";
            std::getline(std::cin, regName);
            std::cout << "  Enter Student ID (e.g. STU006): ";
            std::getline(std::cin, regId);
            std::cout << "  Enter Registration Number (e.g. REG2024006): ";
            std::getline(std::cin, regNum);
            std::cout << "  Enter Email Address: ";
            std::getline(std::cin, regEmail);

            Student newStudent(regId, regName, regNum, regEmail);
            verifier.addStudent(newStudent);
            ranker.addSuspicionScore(regId, regName, 0);
            Display::printSuccess("Successfully Registered: " + regName + " (" + regId + ")");

        } else if (choice == 3) {
            break;
        } else {
            Display::printError("Invalid choice.");
        }
    }
}

// Proctor Portal Simulation
void runProctorDashboard(AuthSystem& auth,
                         IdentityVerifier& verifier,
                         SuspicionRanker& ranker,
                         MonitoringStreamProcessor& stream,
                         NetworkMonitor& network,
                         ConnectionHealth& connection,
                         GradingDistributor& grading) {
    (void)verifier;
    (void)connection;
    Display::printHeader("ADMIN / PROCTOR SIGN-IN");
    std::string username, password;
    std::cout << "  Username: ";
    std::cin >> username;
    std::cout << "  Password: ";
    std::cin >> password;
    std::cin.ignore(10000, '\n');

    if (!auth.login(username, password)) {
        Display::printError("Authentication Failed: Invalid credentials!");
        return;
    }

    Display::printSuccess("Welcome, " + auth.getCurrentFullName() + " (" + auth.getCurrentRole() + ")!");
    Display::printDoubleSeparator();

    int choice = 0;
    while (true) {
        std::vector<std::string> proctorOptions = {
            "View Live Student Suspicion Heap (Max-Heap)",
            "Process Next Live Monitor Alert (FIFO Queue)",
            "Inspect IP Sharing Networks & Proxy Clusters (Graph)",
            "Review Grader Workload Distribution (Min-Heap)",
            "Configure Individual Modules (Interactive Panels)",
            "Log Out"
        };

        Display::printMenu("Proctor Dashboard: " + auth.getCurrentFullName(), proctorOptions);
        std::cout << "  \033[1mEnter choice (1-6): \033[0m";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            Display::printError("Invalid choice.");
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            ranker.displayRanking();

        } else if (choice == 2) {
            if (stream.isEmpty()) {
                Display::printSuccess("No pending proctoring stream alerts. All clear!");
            } else {
                Display::printInfo("Processing next live monitoring event...");
                MonitorEvent event = stream.processNextEvent();
                Display::printWarning("ALERT DISPATCHED:");
                std::cout << "  Type:      " << event.eventType << std::endl;
                std::cout << "  Time:      " << event.timestamp << std::endl;
                std::cout << "  Details:   " << event.details << std::endl;
                std::cout << "  Severity:  " << event.severity << std::endl;
                Display::printSuccess("Alert acknowledged and archived.");
            }

        } else if (choice == 3) {
            network.displayNetwork();
            Display::printSeparator();
            network.detectSuspiciousClusters(2); // Flag clusters of size >= 2

        } else if (choice == 4) {
            grading.displayWorkload();
            Display::printSeparator();
            grading.displayAssignmentLog();

        } else if (choice == 5) {
            while (true) {
                std::vector<std::string> subOptions = {
                    "Banned Word Detection        [Trie]",
                    "Student Activity Logger      [Linked List]",
                    "Live Monitoring Stream       [Queue]",
                    "Student Identity Verification[Hash Map]",
                    "Suspicion Ranking System     [Max-Heap]",
                    "Student Network Monitoring   [Graph + BFS]",
                    "Connection Health Monitoring [Dijkstra]",
                    "Smart Grading Distributor    [Min-Heap]",
                    "Back to Proctor Menu"
                };
                Display::printMenu("Sub-Module Configurator", subOptions);
                std::cout << "  Select module to configure (1-9): ";
                int subChoice = 0;
                std::cin >> subChoice;
                std::cin.ignore(10000, '\n');

                if (subChoice == 1) BannedWordDetector::runInteractive();
                else if (subChoice == 2) ActivityLogger::runInteractive();
                else if (subChoice == 3) MonitoringStreamProcessor::runInteractive();
                else if (subChoice == 4) IdentityVerifier::runInteractive();
                else if (subChoice == 5) SuspicionRanker::runInteractive();
                else if (subChoice == 6) NetworkMonitor::runInteractive();
                else if (subChoice == 7) ConnectionHealth::runInteractive();
                else if (subChoice == 8) GradingDistributor::runInteractive();
                else if (subChoice == 9) break;
                else Display::printError("Invalid choice.");
            }

        } else if (choice == 6) {
            auth.logout();
            Display::printSuccess("Logged out of Proctor Dashboard successfully.");
            break;
        } else {
            Display::printError("Invalid choice.");
        }
    }
}

// Automated Demo of All Modules
void runAllModulesDemo() {
    Display::printHeader("RUNNING COMPLETE EXAMGUARD AUTOMATED DEMO");
    Display::printInfo("Demonstrating all 8 modules sequentially with preloaded data...");
    Display::printDoubleSeparator();

    BannedWordDetector::runDemo();
    ActivityLogger::runDemo();
    MonitoringStreamProcessor::runDemo();
    IdentityVerifier::runDemo();
    SuspicionRanker::runDemo();
    NetworkMonitor::runDemo();
    ConnectionHealth::runDemo();
    GradingDistributor::runDemo();

    Display::printHeader("ALL MODULES AUTOMATED DEMO COMPLETE");
    Display::printSuccess("ExamGuard system demonstrated successfully!");
    Display::printInfo("8/8 modules executed without errors.");
    Display::printDoubleSeparator();
}

int main() {
    // 1. Initialize shared state coordinates
    AuthSystem auth;
    IdentityVerifier verifier;
    SuspicionRanker ranker;
    MonitoringStreamProcessor stream;
    NetworkMonitor network;
    ConnectionHealth connection;
    GradingDistributor grading;
    BannedWordDetector bannedDetector;

    // 2. Pre-populate verifier and ranker
    verifier.addStudent(Student("STU001", "Aarav Sharma", "REG2024001", "aarav@university.edu"));
    verifier.addStudent(Student("STU002", "Priya Patel", "REG2024002", "priya@university.edu"));
    verifier.addStudent(Student("STU003", "Rahul Kumar", "REG2024003", "rahul@university.edu"));
    verifier.addStudent(Student("STU004", "Sneha Gupta", "REG2024004", "sneha@university.edu"));
    verifier.addStudent(Student("STU005", "Vikram Singh", "REG2024005", "vikram@university.edu"));

    ranker.addSuspicionScore("STU001", "Aarav Sharma", 15);
    ranker.addSuspicionScore("STU002", "Priya Patel", 5);
    ranker.addSuspicionScore("STU003", "Rahul Kumar", 30);
    ranker.addSuspicionScore("STU004", "Sneha Gupta", 10);
    ranker.addSuspicionScore("STU005", "Vikram Singh", 45);

    // Pre-populate Banned Words
    std::vector<std::string> defaultBannedWords = {"cheat", "cheating", "answers", "google", "copy", "paste", "hack", "proxy", "leaked", "plagiarism"};
    for (const std::string& word : defaultBannedWords) {
        bannedDetector.insertWord(word);
    }

    // Pre-populate Network sharing
    network.addConnection("Student_A", "Proxy_Server_1");
    network.addConnection("Student_B", "Proxy_Server_1");
    network.addConnection("Student_C", "Proxy_Server_1");
    network.addConnection("Student_D", "Exam_Server_1");
    network.addConnection("Student_E", "Exam_Server_1");
    network.addConnection("Student_F", "Proxy_Server_2");
    network.addConnection("Student_G", "Proxy_Server_2");

    // Pre-populate connection servers
    connection.addServerLink("Student_Gateway", "Auth_Server", 15);
    connection.addServerLink("Student_Gateway", "CDN_Node_1", 30);
    connection.addServerLink("Auth_Server", "Exam_Server", 25);
    connection.addServerLink("CDN_Node_1", "Exam_Server", 10);
    connection.addServerLink("Exam_Server", "Database", 20);
    connection.addServerLink("Auth_Server", "Monitoring_Hub", 45);
    connection.addServerLink("CDN_Node_1", "Backup_Server", 120);
    connection.addServerLink("Monitoring_Hub", "Database", 35);
    connection.addServerLink("Backup_Server", "Database", 150);
    connection.addServerLink("Student_Gateway", "Monitoring_Hub", 80);

    // Pre-populate grading distributor
    grading.addGrader("Dr. Mehta", "GRD001");
    grading.addGrader("Prof. Iyer", "GRD002");
    grading.addGrader("Dr. Kapoor", "GRD003");
    grading.addGrader("Prof. Nair", "GRD004");

    Display::printBanner();

    int choice = 0;
    while (true) {
        std::vector<std::string> mainOptions = {
            "Student Portal (Simulate Exam Taking)",
            "Admin / Proctor Dashboard (Live Control Panel)",
            "Run Automated Demo (All Modules Sequential)",
            "Exit"
        };

        Display::printMenu("ExamGuard — Welcome Screen", mainOptions);
        std::cout << "  \033[1mSelect your Portal Choice (1-4): \033[0m";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            Display::printError("Invalid input. Please choose 1-4.");
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            runStudentPortal(verifier, ranker, stream, connection, grading, bannedDetector);
        } else if (choice == 2) {
            runProctorDashboard(auth, verifier, ranker, stream, network, connection, grading);
        } else if (choice == 3) {
            runAllModulesDemo();
        } else if (choice == 4) {
            Display::printHeader("Goodbye!");
            Display::printSuccess("Thank you for using ExamGuard.");
            Display::printInfo("Online Exam Proctoring Anomaly Flag System v1.0");
            Display::printDoubleSeparator();
            return 0;
        } else {
            Display::printError("Invalid option. Try again.");
        }
    }

    return 0;
}
