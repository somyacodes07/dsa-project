#include <algorithm>
#include <chrono>
#include <climits>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>


#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H


namespace Display {

    void printHeader(const std::string& title);
    void printSubHeader(const std::string& title);
    void printSeparator();
    void printDoubleSeparator();

    void printSuccess(const std::string& message);
    void printError(const std::string& message);
    void printWarning(const std::string& message);
    void printInfo(const std::string& message);

    void printMenu(const std::string& title, const std::vector<std::string>& options);
    void pressEnterToContinue();

    void printBanner();

    void printTableRow(const std::string& col1, const std::string& col2, const std::string& col3);
    void printTableHeader(const std::string& col1, const std::string& col2, const std::string& col3);

}

#endif
#ifndef ADMIN_H
#define ADMIN_H


struct AdminUser {
    std::string username;
    std::string password;
    std::string role;
    std::string fullName;

    AdminUser() {
        username = "";
        password = "";
        role = "";
        fullName = "";
    }

    AdminUser(std::string user, std::string pass, std::string role, std::string name) {
        this->username = user;
        this->password = pass;
        this->role = role;
        this->fullName = name;
    }
};

class AuthSystem {
private:
    std::vector<AdminUser> registeredUsers;
    AdminUser currentUser;
    bool loggedIn;

public:
    AuthSystem() {
        loggedIn = false;
        registeredUsers.push_back(AdminUser("admin", "examguard2026", "Administrator", "Dr. Rajesh Kumar"));
        registeredUsers.push_back(AdminUser("proctor", "monitor123", "Proctor", "Prof. Anita Desai"));
        registeredUsers.push_back(AdminUser("examcell", "exam@456", "Exam Cell", "Amit Verma"));
    }

    bool login(const std::string& username, const std::string& password) {
        for (int i = 0; i < (int)registeredUsers.size(); i++) {
            if (registeredUsers[i].username == username && registeredUsers[i].password == password) {
                currentUser = registeredUsers[i];
                loggedIn = true;
                return true;
            }
        }
        return false;
    }

    void logout() {
        loggedIn = false;
        currentUser = AdminUser();
    }

    bool isLoggedIn() { return loggedIn; }
    std::string getCurrentUsername() { return currentUser.username; }
    std::string getCurrentRole() { return currentUser.role; }
    std::string getCurrentFullName() { return currentUser.fullName; }
};

#endif
#ifndef STUDENT_H
#define STUDENT_H


struct Student {
    std::string studentId;
    std::string name;
    std::string registrationNumber;
    std::string email;
    int suspicionScore;

    Student() {
        studentId = "";
        name = "";
        registrationNumber = "";
        email = "";
        suspicionScore = 0;
    }

    Student(std::string id, std::string name, std::string regNum, std::string email) {
        this->studentId = id;
        this->name = name;
        this->registrationNumber = regNum;
        this->email = email;
        this->suspicionScore = 0;
    }
};

#endif
#ifndef MONITOR_EVENT_H
#define MONITOR_EVENT_H


struct MonitorEvent {
    std::string eventType;
    std::string timestamp;
    std::string details;
    int severity;

    MonitorEvent() {
        eventType = "";
        timestamp = "";
        details = "";
        severity = 0;
    }

    MonitorEvent(std::string type, std::string time, std::string details, int severity) {
        this->eventType = type;
        this->timestamp = time;
        this->details = details;
        this->severity = severity;
    }
};

#endif
#ifndef BANNED_WORD_DETECTOR_H
#define BANNED_WORD_DETECTOR_H

#ifndef TRIE_NODE_H
#define TRIE_NODE_H

const int ALPHABET_SIZE = 26;

struct TrieNode {
    TrieNode* children[ALPHABET_SIZE];
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            children[i] = nullptr;
        }
    }
};

#endif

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
#ifndef ACTIVITY_LOGGER_H
#define ACTIVITY_LOGGER_H

#ifndef ACTIVITY_NODE_H
#define ACTIVITY_NODE_H


struct ActivityNode {
    std::string action;
    std::string timestamp;
    std::string details;
    ActivityNode* next;

    ActivityNode(std::string action, std::string timestamp, std::string details) {
        this->action = action;
        this->timestamp = timestamp;
        this->details = details;
        this->next = nullptr;
    }
};

#endif

class ActivityLogger {
private:
    ActivityNode* head;
    ActivityNode* tail;
    int activityCount;

public:
    ActivityLogger();
    ~ActivityLogger();

    void addActivity(const std::string& action, const std::string& timestamp, const std::string& details);
    void displayTimeline();
    void replayActivities();
    int getActivityCount();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef MONITORING_STREAM_PROCESSOR_H
#define MONITORING_STREAM_PROCESSOR_H


class MonitoringStreamProcessor {
private:
    std::queue<MonitorEvent> eventQueue;
    int totalProcessed;

public:
    MonitoringStreamProcessor();

    void addEvent(const MonitorEvent& event);
    MonitorEvent processNextEvent();
    void showPendingEvents();
    int getPendingCount();
    int getTotalProcessed();
    bool isEmpty();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef IDENTITY_VERIFIER_H
#define IDENTITY_VERIFIER_H


class IdentityVerifier {
private:
    std::unordered_map<std::string, Student> studentById;
    std::unordered_map<std::string, Student> studentByRegistration;
    int totalStudents;

public:
    IdentityVerifier();

    void addStudent(const Student& student);
    bool verifyByStudentId(const std::string& id);
    bool verifyByRegistration(const std::string& regNumber);
    Student getStudentById(const std::string& id);
    Student getStudentByRegistration(const std::string& regNumber);
    void displayAllStudents();
    int getTotalStudents();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef SUSPICION_RANKER_H
#define SUSPICION_RANKER_H


struct SuspicionEntry {
    std::string studentId;
    std::string studentName;
    int suspicionScore;

    bool operator<(const SuspicionEntry& other) const {
        return suspicionScore < other.suspicionScore;
    }
};

class SuspicionRanker {
private:
    std::unordered_map<std::string, SuspicionEntry> studentScores;

public:
    SuspicionRanker();

    void addSuspicionScore(const std::string& studentId, const std::string& name, int score);
    void updateSuspicionScore(const std::string& studentId, int additionalScore, const std::string& reason);
    void displayRanking();
    SuspicionEntry getMostSuspicious();
    int getStudentCount();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef NETWORK_MONITOR_H
#define NETWORK_MONITOR_H


class NetworkMonitor {
private:
    std::unordered_map<std::string, std::vector<std::string>> adjacencyList;

    void bfsComponent(const std::string& startNode,
                      std::unordered_set<std::string>& visited,
                      std::vector<std::string>& component);

public:
    NetworkMonitor();

    void addConnection(const std::string& node1, const std::string& node2);
    void displayNetwork();
    std::vector<std::vector<std::string>> findConnectedComponents();
    void detectSuspiciousClusters(int suspiciousThreshold);
    int getNodeCount();
    int getEdgeCount();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef CONNECTION_HEALTH_H
#define CONNECTION_HEALTH_H

#ifndef GRAPH_EDGE_H
#define GRAPH_EDGE_H


struct GraphEdge {
    std::string destination;
    int weight;

    GraphEdge(std::string destination, int weight) {
        this->destination = destination;
        this->weight = weight;
    }
};

#endif

class ConnectionHealth {
private:
    std::unordered_map<std::string, std::vector<GraphEdge>> adjacencyList;

public:
    ConnectionHealth();

    void addServerLink(const std::string& server1, const std::string& server2, int latency);
    std::pair<int, std::vector<std::string>> findShortestPath(const std::string& source, const std::string& destination);
    void displayAllRoutes();
    void detectUnstableConnections(int latencyThreshold);
    int getServerCount();

    static void runDemo();
    static void runInteractive();
};

#endif
#ifndef GRADING_DISTRIBUTOR_H
#define GRADING_DISTRIBUTOR_H

#ifndef GRADER_H
#define GRADER_H


struct Grader {
    std::string graderId;
    std::string name;
    int currentLoad;

    Grader() {
        graderId = "";
        name = "";
        currentLoad = 0;
    }

    Grader(std::string id, std::string name) {
        this->graderId = id;
        this->name = name;
        this->currentLoad = 0;
    }

    bool operator>(const Grader& other) const {
        return currentLoad > other.currentLoad;
    }
};

#endif

class GradingDistributor {
private:
    std::priority_queue<Grader, std::vector<Grader>, std::greater<Grader>> graderHeap;
    std::vector<std::string> assignmentLog;

public:
    GradingDistributor();

    void addGrader(const std::string& name, const std::string& id);
    void assignExam(const std::string& examId, const std::string& studentName);
    void displayWorkload();
    void displayAssignmentLog();
    int getGraderCount();

    static void runDemo();
    static void runInteractive();
};

#endif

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

ActivityLogger::ActivityLogger() {
    head = nullptr;
    tail = nullptr;
    activityCount = 0;
}

ActivityLogger::~ActivityLogger() {
    ActivityNode* current = head;
    while (current != nullptr) {
        ActivityNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

void ActivityLogger::addActivity(const std::string& action, const std::string& timestamp, const std::string& details) {
    ActivityNode* newNode = new ActivityNode(action, timestamp, details);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }

    activityCount++;
}

void ActivityLogger::displayTimeline() {
    Display::printSubHeader("Complete Activity Timeline");

    if (head == nullptr) {
        Display::printWarning("No activities recorded yet.");
        return;
    }

    ActivityNode* current = head;
    int index = 1;

    while (current != nullptr) {
        std::cout << "  ";
        if (current->next != nullptr) {
            std::cout << "  ├─ ";
        } else {
            std::cout << "  └─ ";
        }

        std::cout << "\033[1m\033[36m[" << index << "]\033[0m ";
        std::cout << "\033[33m" << current->timestamp << "\033[0m";
        std::cout << " │ ";
        std::cout << "\033[1m\033[37m" << current->action << "\033[0m";
        std::cout << " → " << current->details;
        std::cout << std::endl;

        current = current->next;
        index++;
    }

    std::cout << std::endl;
    Display::printInfo("Total activities: " + std::to_string(activityCount));
}

void ActivityLogger::replayActivities() {
    Display::printSubHeader("Replaying Activity Sequence");

    if (head == nullptr) {
        Display::printWarning("No activities to replay.");
        return;
    }

    ActivityNode* current = head;
    int index = 1;

    while (current != nullptr) {
        std::cout << "\033[1m\033[32m  ▶ Replaying [" << index << "/" << activityCount << "]: \033[0m";
        std::cout << current->action << " at " << current->timestamp;
        std::cout << std::endl;
        std::cout << "    Details: " << current->details << std::endl;
        std::cout << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        current = current->next;
        index++;
    }

    Display::printSuccess("Replay complete.");
}

int ActivityLogger::getActivityCount() {
    return activityCount;
}

void ActivityLogger::runDemo() {
    Display::printHeader("MODULE 2: Student Browser Activity Logger (Linked List)");

    Display::printInfo("WHY LINKED LIST?");
    Display::printInfo("- O(1) append with tail pointer");
    Display::printInfo("- Preserves exact insertion order");
    Display::printInfo("- Sequential traversal for timeline replay");
    Display::printInfo("- Dynamic size — no pre-allocation needed");
    Display::printSeparator();

    ActivityLogger logger;

    Display::printSubHeader("Step 1: Recording Student Activities");

    logger.addActivity("EXAM_START", "10:00:00", "Student began the exam");
    Display::printSuccess("Logged: EXAM_START at 10:00:00");

    logger.addActivity("OPEN_TAB", "10:02:15", "Opened new browser tab");
    Display::printSuccess("Logged: OPEN_TAB at 10:02:15");

    logger.addActivity("SEARCH_QUERY", "10:02:45", "Searched: 'data structures answers'");
    Display::printSuccess("Logged: SEARCH_QUERY at 10:02:45");

    logger.addActivity("SWITCH_TAB", "10:03:10", "Switched to exam tab");
    Display::printSuccess("Logged: SWITCH_TAB at 10:03:10");

    logger.addActivity("COPY_TEXT", "10:05:30", "Copied text from clipboard");
    Display::printSuccess("Logged: COPY_TEXT at 10:05:30");

    logger.addActivity("PASTE_TEXT", "10:05:35", "Pasted text into answer box");
    Display::printSuccess("Logged: PASTE_TEXT at 10:05:35");

    logger.addActivity("SWITCH_TAB", "10:08:00", "Switched to another tab");
    Display::printSuccess("Logged: SWITCH_TAB at 10:08:00");

    logger.addActivity("FACE_NOT_DETECTED", "10:08:05", "Webcam: No face in frame");
    Display::printSuccess("Logged: FACE_NOT_DETECTED at 10:08:05");

    logger.addActivity("SWITCH_TAB", "10:10:20", "Switched back to exam");
    Display::printSuccess("Logged: SWITCH_TAB at 10:10:20");

    logger.addActivity("SUBMIT_ANSWER", "10:15:00", "Submitted answer for Question 3");
    Display::printSuccess("Logged: SUBMIT_ANSWER at 10:15:00");

    logger.addActivity("EXAM_END", "10:30:00", "Student ended the exam");
    Display::printSuccess("Logged: EXAM_END at 10:30:00");

    std::cout << std::endl;
    Display::printInfo("Total activities logged: " + std::to_string(logger.getActivityCount()));

    Display::printSubHeader("Step 2: Displaying Complete Timeline");
    logger.displayTimeline();

    Display::printSubHeader("Step 3: Replaying Activity Sequence");
    logger.replayActivities();

    Display::printDoubleSeparator();
    Display::printSuccess("Activity Logger Module Demo Complete");
    Display::printDoubleSeparator();
}

void ActivityLogger::runInteractive() {
    Display::printHeader("MODULE 2: Student Browser Activity Logger (Linked List)");
    Display::printInfo("Interactive Mode — Log and replay student activities");
    Display::printSeparator();

    ActivityLogger logger;

    logger.addActivity("EXAM_START", "10:00:00", "Student began the exam");
    logger.addActivity("OPEN_TAB", "10:02:15", "Opened new browser tab");
    logger.addActivity("SWITCH_TAB", "10:03:10", "Switched to exam tab");
    Display::printSuccess("Pre-loaded 3 sample activities.");

    int choice = 0;
    std::string action, timestamp, details;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Log a new activity",
            "Display complete timeline",
            "Replay all activities",
            "Show activity count",
            "Back to Main Menu"
        };
        Display::printMenu("Activity Logger", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter action type (e.g. OPEN_TAB, COPY_TEXT, SEARCH_QUERY): ";
            std::getline(std::cin, action);
            std::cout << "  Enter timestamp (e.g. 10:05:30): ";
            std::getline(std::cin, timestamp);
            std::cout << "  Enter details: ";
            std::getline(std::cin, details);
            logger.addActivity(action, timestamp, details);
            Display::printSuccess("Activity logged: " + action + " at " + timestamp);

        } else if (choice == 2) {
            logger.displayTimeline();

        } else if (choice == 3) {
            logger.replayActivities();

        } else if (choice == 4) {
            Display::printInfo("Total activities: " + std::to_string(logger.getActivityCount()));

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

IdentityVerifier::IdentityVerifier() {
    totalStudents = 0;
}

void IdentityVerifier::addStudent(const Student& student) {
    studentById[student.studentId] = student;
    studentByRegistration[student.registrationNumber] = student;
    totalStudents++;
}

bool IdentityVerifier::verifyByStudentId(const std::string& id) {
    return studentById.find(id) != studentById.end();
}

bool IdentityVerifier::verifyByRegistration(const std::string& regNumber) {
    return studentByRegistration.find(regNumber) != studentByRegistration.end();
}

Student IdentityVerifier::getStudentById(const std::string& id) {
    return studentById[id];
}

Student IdentityVerifier::getStudentByRegistration(const std::string& regNumber) {
    return studentByRegistration[regNumber];
}

void IdentityVerifier::displayAllStudents() {
    Display::printSubHeader("All Registered Students");

    Display::printTableHeader("Student ID", "Name", "Reg Number");

    for (auto it = studentById.begin(); it != studentById.end(); it++) {
        Student student = it->second;
        Display::printTableRow(student.studentId, student.name, student.registrationNumber);
    }

    std::cout << "\033[36m  └────────────────────┴────────────────────┴────────────────────┘\033[0m" << std::endl;
    std::cout << std::endl;
    Display::printInfo("Total registered students: " + std::to_string(totalStudents));
}

int IdentityVerifier::getTotalStudents() {
    return totalStudents;
}

void IdentityVerifier::runDemo() {
    Display::printHeader("MODULE 4: Student Identity Verification (Hash Map)");

    Display::printInfo("WHY HASH MAP (unordered_map)?");
    Display::printInfo("- O(1) average-case lookup by key");
    Display::printInfo("- Dual maps enable search by Student ID or Registration Number");
    Display::printInfo("- Instant verification during exam check-in");
    Display::printInfo("- Scales efficiently with thousands of students");
    Display::printSeparator();

    IdentityVerifier verifier;

    Display::printSubHeader("Step 1: Registering Students");

    verifier.addStudent(Student("STU001", "Aarav Sharma", "REG2024001", "aarav@university.edu"));
    Display::printSuccess("Registered: Aarav Sharma (STU001 / REG2024001)");

    verifier.addStudent(Student("STU002", "Priya Patel", "REG2024002", "priya@university.edu"));
    Display::printSuccess("Registered: Priya Patel (STU002 / REG2024002)");

    verifier.addStudent(Student("STU003", "Rahul Kumar", "REG2024003", "rahul@university.edu"));
    Display::printSuccess("Registered: Rahul Kumar (STU003 / REG2024003)");

    verifier.addStudent(Student("STU004", "Sneha Gupta", "REG2024004", "sneha@university.edu"));
    Display::printSuccess("Registered: Sneha Gupta (STU004 / REG2024004)");

    verifier.addStudent(Student("STU005", "Vikram Singh", "REG2024005", "vikram@university.edu"));
    Display::printSuccess("Registered: Vikram Singh (STU005 / REG2024005)");

    verifier.addStudent(Student("STU006", "Ananya Reddy", "REG2024006", "ananya@university.edu"));
    Display::printSuccess("Registered: Ananya Reddy (STU006 / REG2024006)");

    std::cout << std::endl;
    Display::printInfo("Total students registered: " + std::to_string(verifier.getTotalStudents()));

    Display::printSubHeader("Step 2: Verifying by Student ID");

    std::vector<std::string> idsToVerify = {"STU001", "STU003", "STU999", "STU005"};

    for (int i = 0; i < (int)idsToVerify.size(); i++) {
        bool verified = verifier.verifyByStudentId(idsToVerify[i]);
        if (verified) {
            Student student = verifier.getStudentById(idsToVerify[i]);
            Display::printSuccess("VERIFIED: " + idsToVerify[i] + " → " + student.name);
        } else {
            Display::printError("FAILED: " + idsToVerify[i] + " → Student not found!");
        }
    }

    Display::printSubHeader("Step 3: Verifying by Registration Number");

    std::vector<std::string> regsToVerify = {"REG2024002", "REG2024006", "REG2024099"};

    for (int i = 0; i < (int)regsToVerify.size(); i++) {
        bool verified = verifier.verifyByRegistration(regsToVerify[i]);
        if (verified) {
            Student student = verifier.getStudentByRegistration(regsToVerify[i]);
            Display::printSuccess("VERIFIED: " + regsToVerify[i] + " → " + student.name);
        } else {
            Display::printError("FAILED: " + regsToVerify[i] + " → Registration not found!");
        }
    }

    Display::printSubHeader("Step 4: Display All Students");
    verifier.displayAllStudents();

    Display::printDoubleSeparator();
    Display::printSuccess("Identity Verification Module Demo Complete");
    Display::printDoubleSeparator();
}

void IdentityVerifier::runInteractive() {
    Display::printHeader("MODULE 4: Student Identity Verification (Hash Map)");
    Display::printInfo("Interactive Mode — Register and verify students");
    Display::printSeparator();

    IdentityVerifier verifier;

    verifier.addStudent(Student("STU001", "Aarav Sharma", "REG2024001", "aarav@university.edu"));
    verifier.addStudent(Student("STU002", "Priya Patel", "REG2024002", "priya@university.edu"));
    verifier.addStudent(Student("STU003", "Rahul Kumar", "REG2024003", "rahul@university.edu"));
    Display::printSuccess("Pre-loaded 3 students into the system.");

    int choice = 0;
    std::string id, name, regNum, email;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Register a new student",
            "Verify by Student ID",
            "Verify by Registration Number",
            "Display all students",
            "Back to Main Menu"
        };
        Display::printMenu("Identity Verifier", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter Student ID (e.g. STU004): ";
            std::getline(std::cin, id);
            std::cout << "  Enter Full Name: ";
            std::getline(std::cin, name);
            std::cout << "  Enter Registration Number (e.g. REG2024004): ";
            std::getline(std::cin, regNum);
            std::cout << "  Enter Email: ";
            std::getline(std::cin, email);
            verifier.addStudent(Student(id, name, regNum, email));
            Display::printSuccess("Registered: " + name + " (" + id + " / " + regNum + ")");

        } else if (choice == 2) {
            std::cout << "  Enter Student ID to verify: ";
            std::cin >> id;
            if (verifier.verifyByStudentId(id)) {
                Student student = verifier.getStudentById(id);
                Display::printSuccess("VERIFIED: " + id + " -> " + student.name + " (" + student.registrationNumber + ")");
            } else {
                Display::printError("FAILED: " + id + " -> Student not found in system!");
            }

        } else if (choice == 3) {
            std::cout << "  Enter Registration Number to verify: ";
            std::cin >> regNum;
            if (verifier.verifyByRegistration(regNum)) {
                Student student = verifier.getStudentByRegistration(regNum);
                Display::printSuccess("VERIFIED: " + regNum + " -> " + student.name + " (" + student.studentId + ")");
            } else {
                Display::printError("FAILED: " + regNum + " -> Registration not found in system!");
            }

        } else if (choice == 4) {
            verifier.displayAllStudents();

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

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

NetworkMonitor::NetworkMonitor() {
}

void NetworkMonitor::addConnection(const std::string& node1, const std::string& node2) {
    adjacencyList[node1].push_back(node2);
    adjacencyList[node2].push_back(node1);
}

void NetworkMonitor::displayNetwork() {
    Display::printSubHeader("Network Topology (Adjacency List)");

    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        std::string node = it->first;
        std::vector<std::string> neighbors = it->second;

        std::cout << "  \033[1m\033[36m" << node << "\033[0m → ";

        for (int i = 0; i < (int)neighbors.size(); i++) {
            std::cout << "\033[37m" << neighbors[i] << "\033[0m";
            if (i < (int)neighbors.size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << std::endl;
    Display::printInfo("Total nodes: " + std::to_string(getNodeCount()));
}

void NetworkMonitor::bfsComponent(const std::string& startNode,
                                  std::unordered_set<std::string>& visited,
                                  std::vector<std::string>& component) {
    std::queue<std::string> bfsQueue;
    bfsQueue.push(startNode);
    visited.insert(startNode);

    while (!bfsQueue.empty()) {
        std::string currentNode = bfsQueue.front();
        bfsQueue.pop();
        component.push_back(currentNode);

        std::vector<std::string> neighbors = adjacencyList[currentNode];
        for (int i = 0; i < (int)neighbors.size(); i++) {
            if (visited.find(neighbors[i]) == visited.end()) {
                visited.insert(neighbors[i]);
                bfsQueue.push(neighbors[i]);
            }
        }
    }
}

std::vector<std::vector<std::string>> NetworkMonitor::findConnectedComponents() {
    std::vector<std::vector<std::string>> components;
    std::unordered_set<std::string> visited;

    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        std::string node = it->first;
        if (visited.find(node) == visited.end()) {
            std::vector<std::string> component;
            bfsComponent(node, visited, component);
            components.push_back(component);
        }
    }

    return components;
}

void NetworkMonitor::detectSuspiciousClusters(int suspiciousThreshold) {
    Display::printSubHeader("Suspicious Cluster Detection");

    std::vector<std::vector<std::string>> components = findConnectedComponents();

    Display::printInfo("Total connected components found: " + std::to_string(components.size()));
    Display::printInfo("Suspicious threshold: " + std::to_string(suspiciousThreshold) + "+ nodes in a cluster");
    std::cout << std::endl;

    int clusterNumber = 1;
    bool foundSuspicious = false;

    for (int i = 0; i < (int)components.size(); i++) {
        bool isSuspicious = (int)components[i].size() >= suspiciousThreshold;

        if (isSuspicious) {
            std::cout << "  \033[31m\033[1m🚨 SUSPICIOUS CLUSTER #" << clusterNumber << "\033[0m";
            std::cout << " (Size: " << components[i].size() << ")" << std::endl;
            foundSuspicious = true;
        } else {
            std::cout << "  \033[32m✓  Normal Group #" << clusterNumber << "\033[0m";
            std::cout << " (Size: " << components[i].size() << ")" << std::endl;
        }

        std::cout << "     Members: ";
        for (int j = 0; j < (int)components[i].size(); j++) {
            std::cout << components[i][j];
            if (j < (int)components[i].size() - 1) {
                std::cout << " ↔ ";
            }
        }
        std::cout << std::endl << std::endl;

        clusterNumber++;
    }

    if (!foundSuspicious) {
        Display::printSuccess("No suspicious clusters detected.");
    }
}

int NetworkMonitor::getNodeCount() {
    return adjacencyList.size();
}

int NetworkMonitor::getEdgeCount() {
    int totalEdges = 0;
    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        totalEdges += it->second.size();
    }
    return totalEdges / 2;
}

void NetworkMonitor::runDemo() {
    Display::printHeader("MODULE 6: Student Network Monitoring (Graph)");

    Display::printInfo("WHY GRAPH (Adjacency List)?");
    Display::printInfo("- Models connections between students, servers, and proxies");
    Display::printInfo("- BFS finds connected components in O(V+E)");
    Display::printInfo("- Detects clusters of students sharing proxies");
    Display::printInfo("- Adjacency list is space-efficient for sparse networks");
    Display::printSeparator();

    NetworkMonitor monitor;

    Display::printSubHeader("Step 1: Building Network Connections");

    monitor.addConnection("Student_A", "Proxy_Server_1");
    Display::printSuccess("Connected: Student_A ↔ Proxy_Server_1");

    monitor.addConnection("Student_B", "Proxy_Server_1");
    Display::printSuccess("Connected: Student_B ↔ Proxy_Server_1");

    monitor.addConnection("Student_C", "Proxy_Server_1");
    Display::printSuccess("Connected: Student_C ↔ Proxy_Server_1");

    monitor.addConnection("Student_D", "Exam_Server_1");
    Display::printSuccess("Connected: Student_D ↔ Exam_Server_1");

    monitor.addConnection("Student_E", "Exam_Server_1");
    Display::printSuccess("Connected: Student_E ↔ Exam_Server_1");

    monitor.addConnection("Student_F", "Proxy_Server_2");
    Display::printSuccess("Connected: Student_F ↔ Proxy_Server_2");

    monitor.addConnection("Student_G", "Proxy_Server_2");
    Display::printSuccess("Connected: Student_G ↔ Proxy_Server_2");

    monitor.addConnection("Student_H", "Proxy_Server_2");
    Display::printSuccess("Connected: Student_H ↔ Proxy_Server_2");

    monitor.addConnection("Student_I", "Proxy_Server_2");
    Display::printSuccess("Connected: Student_I ↔ Proxy_Server_2");

    monitor.addConnection("Student_J", "Exam_Server_2");
    Display::printSuccess("Connected: Student_J ↔ Exam_Server_2");

    monitor.addConnection("Student_A", "Student_B");
    Display::printSuccess("Connected: Student_A ↔ Student_B (Direct link detected!)");

    std::cout << std::endl;
    Display::printInfo("Total nodes: " + std::to_string(monitor.getNodeCount()));
    Display::printInfo("Total edges: " + std::to_string(monitor.getEdgeCount()));

    Display::printSubHeader("Step 2: Display Network Topology");
    monitor.displayNetwork();

    Display::printSubHeader("Step 3: Finding Connected Components (BFS)");
    std::vector<std::vector<std::string>> components = monitor.findConnectedComponents();

    for (int i = 0; i < (int)components.size(); i++) {
        std::cout << "  \033[1m\033[36mComponent " << (i + 1) << ":\033[0m ";
        for (int j = 0; j < (int)components[i].size(); j++) {
            std::cout << components[i][j];
            if (j < (int)components[i].size() - 1) {
                std::cout << " ↔ ";
            }
        }
        std::cout << std::endl;
    }

    Display::printSubHeader("Step 4: Detecting Suspicious Clusters");
    monitor.detectSuspiciousClusters(4);

    Display::printDoubleSeparator();
    Display::printSuccess("Network Monitoring Module Demo Complete");
    Display::printDoubleSeparator();
}

void NetworkMonitor::runInteractive() {
    Display::printHeader("MODULE 6: Student Network Monitoring (Graph)");
    Display::printInfo("Interactive Mode — Build and analyze network graphs");
    Display::printSeparator();

    NetworkMonitor monitor;

    monitor.addConnection("Student_A", "Proxy_1");
    monitor.addConnection("Student_B", "Proxy_1");
    monitor.addConnection("Student_C", "Exam_Server");
    Display::printSuccess("Pre-loaded 3 connections into the network.");

    int choice = 0;
    std::string node1, node2;
    int threshold;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Add a connection between two nodes",
            "Display network topology",
            "Find connected components (BFS)",
            "Detect suspicious clusters",
            "Show network statistics",
            "Back to Main Menu"
        };
        Display::printMenu("Network Monitor", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter first node (e.g. Student_D): ";
            std::getline(std::cin, node1);
            std::cout << "  Enter second node (e.g. Proxy_2): ";
            std::getline(std::cin, node2);
            monitor.addConnection(node1, node2);
            Display::printSuccess("Connected: " + node1 + " <-> " + node2);

        } else if (choice == 2) {
            monitor.displayNetwork();

        } else if (choice == 3) {
            std::vector<std::vector<std::string>> components = monitor.findConnectedComponents();
            Display::printSubHeader("Connected Components (via BFS)");
            for (int i = 0; i < (int)components.size(); i++) {
                std::cout << "  Component " << (i + 1) << ": ";
                for (int j = 0; j < (int)components[i].size(); j++) {
                    std::cout << components[i][j];
                    if (j < (int)components[i].size() - 1) std::cout << " <-> ";
                }
                std::cout << std::endl;
            }

        } else if (choice == 4) {
            std::cout << "  Enter suspicious cluster size threshold: ";
            std::cin >> threshold;
            monitor.detectSuspiciousClusters(threshold);

        } else if (choice == 5) {
            Display::printInfo("Total nodes: " + std::to_string(monitor.getNodeCount()));
            Display::printInfo("Total edges: " + std::to_string(monitor.getEdgeCount()));

        } else if (choice == 6) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

ConnectionHealth::ConnectionHealth() {
}

void ConnectionHealth::addServerLink(const std::string& server1, const std::string& server2, int latency) {
    adjacencyList[server1].push_back(GraphEdge(server2, latency));
    adjacencyList[server2].push_back(GraphEdge(server1, latency));
}

std::pair<int, std::vector<std::string>> ConnectionHealth::findShortestPath(
    const std::string& source, const std::string& destination) {

    std::unordered_map<std::string, int> distance;
    std::unordered_map<std::string, std::string> previousNode;

    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        distance[it->first] = INT_MAX;
    }
    distance[source] = 0;

    typedef std::pair<int, std::string> DistanceNodePair;
    std::priority_queue<DistanceNodePair, std::vector<DistanceNodePair>, std::greater<DistanceNodePair>> minHeap;
    minHeap.push(std::make_pair(0, source));

    while (!minHeap.empty()) {
        int currentDistance = minHeap.top().first;
        std::string currentNode = minHeap.top().second;
        minHeap.pop();

        if (currentDistance > distance[currentNode]) {
            continue;
        }

        std::vector<GraphEdge> neighbors = adjacencyList[currentNode];
        for (int i = 0; i < (int)neighbors.size(); i++) {
            std::string neighborNode = neighbors[i].destination;
            int edgeWeight = neighbors[i].weight;
            int newDistance = currentDistance + edgeWeight;

            if (newDistance < distance[neighborNode]) {
                distance[neighborNode] = newDistance;
                previousNode[neighborNode] = currentNode;
                minHeap.push(std::make_pair(newDistance, neighborNode));
            }
        }
    }

    std::vector<std::string> path;
    if (distance.find(destination) == distance.end() || distance[destination] == INT_MAX) {
        return std::make_pair(-1, path);
    }

    std::string current = destination;
    while (current != source) {
        path.push_back(current);
        current = previousNode[current];
    }
    path.push_back(source);

    std::reverse(path.begin(), path.end());

    return std::make_pair(distance[destination], path);
}

void ConnectionHealth::displayAllRoutes() {
    Display::printSubHeader("Server Network Topology (Weighted Graph)");

    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        std::string server = it->first;
        std::vector<GraphEdge> edges = it->second;

        std::cout << "  \033[1m\033[36m" << server << "\033[0m" << std::endl;

        for (int i = 0; i < (int)edges.size(); i++) {
            std::string latencyColor;
            if (edges[i].weight > 100) {
                latencyColor = "\033[31m";
            } else if (edges[i].weight > 50) {
                latencyColor = "\033[33m";
            } else {
                latencyColor = "\033[32m";
            }

            std::cout << "     └─→ " << edges[i].destination
                      << " [" << latencyColor << edges[i].weight << "ms\033[0m]"
                      << std::endl;
        }
    }

    std::cout << std::endl;
    Display::printInfo("Total servers: " + std::to_string(getServerCount()));
}

void ConnectionHealth::detectUnstableConnections(int latencyThreshold) {
    Display::printSubHeader("Unstable Connection Detection");
    Display::printInfo("Latency threshold: " + std::to_string(latencyThreshold) + "ms");
    std::cout << std::endl;

    bool foundUnstable = false;

    for (auto it = adjacencyList.begin(); it != adjacencyList.end(); it++) {
        std::string server = it->first;
        std::vector<GraphEdge> edges = it->second;

        for (int i = 0; i < (int)edges.size(); i++) {
            if (edges[i].weight > latencyThreshold) {
                Display::printWarning(server + " ↔ " + edges[i].destination +
                                     " — Latency: " + std::to_string(edges[i].weight) + "ms (UNSTABLE)");
                foundUnstable = true;
            }
        }
    }

    if (!foundUnstable) {
        Display::printSuccess("All connections are within acceptable latency.");
    }
}

int ConnectionHealth::getServerCount() {
    return adjacencyList.size();
}

void ConnectionHealth::runDemo() {
    Display::printHeader("MODULE 7: Connection Health Monitoring (Dijkstra)");

    Display::printInfo("WHY WEIGHTED GRAPH + DIJKSTRA?");
    Display::printInfo("- Models server connections with latency as edge weight");
    Display::printInfo("- Dijkstra finds lowest-latency path in O((V+E) log V)");
    Display::printInfo("- Optimal for routing exam traffic through best paths");
    Display::printInfo("- Detects unstable high-latency connections");
    Display::printSeparator();

    ConnectionHealth healthMonitor;

    Display::printSubHeader("Step 1: Adding Server Links with Latency");

    healthMonitor.addServerLink("Student_Gateway", "Auth_Server", 15);
    Display::printSuccess("Link: Student_Gateway ↔ Auth_Server [15ms]");

    healthMonitor.addServerLink("Student_Gateway", "CDN_Node_1", 30);
    Display::printSuccess("Link: Student_Gateway ↔ CDN_Node_1 [30ms]");

    healthMonitor.addServerLink("Auth_Server", "Exam_Server", 25);
    Display::printSuccess("Link: Auth_Server ↔ Exam_Server [25ms]");

    healthMonitor.addServerLink("CDN_Node_1", "Exam_Server", 10);
    Display::printSuccess("Link: CDN_Node_1 ↔ Exam_Server [10ms]");

    healthMonitor.addServerLink("Exam_Server", "Database", 20);
    Display::printSuccess("Link: Exam_Server ↔ Database [20ms]");

    healthMonitor.addServerLink("Auth_Server", "Monitoring_Hub", 45);
    Display::printSuccess("Link: Auth_Server ↔ Monitoring_Hub [45ms]");

    healthMonitor.addServerLink("CDN_Node_1", "Backup_Server", 120);
    Display::printSuccess("Link: CDN_Node_1 ↔ Backup_Server [120ms]");

    healthMonitor.addServerLink("Monitoring_Hub", "Database", 35);
    Display::printSuccess("Link: Monitoring_Hub ↔ Database [35ms]");

    healthMonitor.addServerLink("Backup_Server", "Database", 150);
    Display::printSuccess("Link: Backup_Server ↔ Database [150ms]");

    healthMonitor.addServerLink("Student_Gateway", "Monitoring_Hub", 80);
    Display::printSuccess("Link: Student_Gateway ↔ Monitoring_Hub [80ms]");

    Display::printSubHeader("Step 2: Display Network Topology");
    healthMonitor.displayAllRoutes();

    Display::printSubHeader("Step 3: Finding Shortest Path (Dijkstra's Algorithm)");

    std::vector<std::pair<std::string, std::string>> pathQueries = {
        {"Student_Gateway", "Database"},
        {"Student_Gateway", "Backup_Server"},
        {"Auth_Server", "Database"}
    };

    for (int i = 0; i < (int)pathQueries.size(); i++) {
        std::string source = pathQueries[i].first;
        std::string dest = pathQueries[i].second;

        std::pair<int, std::vector<std::string>> result = healthMonitor.findShortestPath(source, dest);
        int totalLatency = result.first;
        std::vector<std::string> path = result.second;

        std::cout << std::endl;
        std::cout << "  \033[1m\033[36mRoute: " << source << " → " << dest << "\033[0m" << std::endl;

        if (totalLatency == -1) {
            Display::printError("No path found!");
        } else {
            std::cout << "  Path: ";
            for (int j = 0; j < (int)path.size(); j++) {
                std::cout << "\033[37m" << path[j] << "\033[0m";
                if (j < (int)path.size() - 1) {
                    std::cout << " → ";
                }
            }
            std::cout << std::endl;
            std::cout << "  \033[32mTotal latency: " << totalLatency << "ms\033[0m" << std::endl;
        }
    }

    Display::printSubHeader("Step 4: Detecting Unstable Connections");
    healthMonitor.detectUnstableConnections(100);

    Display::printDoubleSeparator();
    Display::printSuccess("Connection Health Module Demo Complete");
    Display::printDoubleSeparator();
}

void ConnectionHealth::runInteractive() {
    Display::printHeader("MODULE 7: Connection Health Monitoring (Dijkstra)");
    Display::printInfo("Interactive Mode — Build server network and find optimal routes");
    Display::printSeparator();

    ConnectionHealth healthMonitor;

    healthMonitor.addServerLink("Gateway", "Auth_Server", 15);
    healthMonitor.addServerLink("Gateway", "CDN", 30);
    healthMonitor.addServerLink("Auth_Server", "Exam_Server", 25);
    healthMonitor.addServerLink("CDN", "Exam_Server", 10);
    healthMonitor.addServerLink("Exam_Server", "Database", 20);
    Display::printSuccess("Pre-loaded 5 server links into the network.");

    int choice = 0;
    std::string server1, server2;
    int latency, threshold;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Add a server link with latency",
            "Find shortest path (Dijkstra)",
            "Display network topology",
            "Detect unstable connections",
            "Back to Main Menu"
        };
        Display::printMenu("Connection Health Monitor", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter server 1 name: ";
            std::getline(std::cin, server1);
            std::cout << "  Enter server 2 name: ";
            std::getline(std::cin, server2);
            std::cout << "  Enter latency in ms: ";
            std::cin >> latency;
            healthMonitor.addServerLink(server1, server2, latency);
            Display::printSuccess("Link: " + server1 + " <-> " + server2 + " [" + std::to_string(latency) + "ms]");

        } else if (choice == 2) {
            std::cin.ignore();
            std::cout << "  Enter source server: ";
            std::getline(std::cin, server1);
            std::cout << "  Enter destination server: ";
            std::getline(std::cin, server2);

            std::pair<int, std::vector<std::string>> result = healthMonitor.findShortestPath(server1, server2);
            int totalLatency = result.first;
            std::vector<std::string> path = result.second;

            if (totalLatency == -1) {
                Display::printError("No path found between " + server1 + " and " + server2 + "!");
            } else {
                std::cout << "  Path: ";
                for (int j = 0; j < (int)path.size(); j++) {
                    std::cout << path[j];
                    if (j < (int)path.size() - 1) std::cout << " -> ";
                }
                std::cout << std::endl;
                Display::printSuccess("Total latency: " + std::to_string(totalLatency) + "ms");
            }

        } else if (choice == 3) {
            healthMonitor.displayAllRoutes();

        } else if (choice == 4) {
            std::cout << "  Enter latency threshold (ms): ";
            std::cin >> threshold;
            healthMonitor.detectUnstableConnections(threshold);

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

MonitoringStreamProcessor::MonitoringStreamProcessor() {
    totalProcessed = 0;
}

void MonitoringStreamProcessor::addEvent(const MonitorEvent& event) {
    eventQueue.push(event);
}

MonitorEvent MonitoringStreamProcessor::processNextEvent() {
    MonitorEvent event = eventQueue.front();
    eventQueue.pop();
    totalProcessed++;
    return event;
}

void MonitoringStreamProcessor::showPendingEvents() {
    Display::printSubHeader("Pending Events in Queue");

    if (eventQueue.empty()) {
        Display::printInfo("Queue is empty. No pending events.");
        return;
    }

    std::queue<MonitorEvent> tempQueue = eventQueue;
    int position = 1;

    while (!tempQueue.empty()) {
        MonitorEvent event = tempQueue.front();
        tempQueue.pop();

        std::string severityLabel;
        if (event.severity >= 8) {
            severityLabel = "\033[31m[CRITICAL]\033[0m";
        } else if (event.severity >= 5) {
            severityLabel = "\033[33m[WARNING]\033[0m";
        } else {
            severityLabel = "\033[32m[NORMAL]\033[0m";
        }

        std::cout << "  " << position << ". " << severityLabel << " ";
        std::cout << "\033[1m" << event.eventType << "\033[0m";
        std::cout << " | " << event.timestamp;
        std::cout << " | " << event.details;
        std::cout << " | Severity: " << event.severity;
        std::cout << std::endl;

        position++;
    }

    std::cout << std::endl;
    Display::printInfo("Pending events: " + std::to_string(eventQueue.size()));
}

int MonitoringStreamProcessor::getPendingCount() {
    return eventQueue.size();
}

int MonitoringStreamProcessor::getTotalProcessed() {
    return totalProcessed;
}

bool MonitoringStreamProcessor::isEmpty() {
    return eventQueue.empty();
}

void MonitoringStreamProcessor::runDemo() {
    Display::printHeader("MODULE 3: Live Monitoring Stream Processor (Queue)");

    Display::printInfo("WHY QUEUE (FIFO)?");
    Display::printInfo("- Maintains exact arrival order of monitoring events");
    Display::printInfo("- O(1) enqueue and dequeue operations");
    Display::printInfo("- Natural model for stream processing pipelines");
    Display::printInfo("- Events processed in the order they are received");
    Display::printSeparator();

    MonitoringStreamProcessor processor;

    Display::printSubHeader("Step 1: Incoming Monitoring Events");

    processor.addEvent(MonitorEvent("WEBCAM_FRAME", "10:00:01", "Face detected - 1 person", 1));
    Display::printSuccess("Event queued: WEBCAM_FRAME (Severity: 1)");

    processor.addEvent(MonitorEvent("KEYBOARD_EVENT", "10:00:03", "Rapid typing detected", 2));
    Display::printSuccess("Event queued: KEYBOARD_EVENT (Severity: 2)");

    processor.addEvent(MonitorEvent("MOUSE_CLICK", "10:00:05", "Click outside exam window", 5));
    Display::printSuccess("Event queued: MOUSE_CLICK (Severity: 5)");

    processor.addEvent(MonitorEvent("FACE_DETECTION", "10:00:07", "Multiple faces detected - 2 persons", 9));
    Display::printSuccess("Event queued: FACE_DETECTION (Severity: 9)");

    processor.addEvent(MonitorEvent("AUDIO_WARNING", "10:00:09", "Voice conversation detected", 8));
    Display::printSuccess("Event queued: AUDIO_WARNING (Severity: 8)");

    processor.addEvent(MonitorEvent("WEBCAM_FRAME", "10:00:11", "Face detected - 1 person", 1));
    Display::printSuccess("Event queued: WEBCAM_FRAME (Severity: 1)");

    processor.addEvent(MonitorEvent("SCREEN_SHARE", "10:00:13", "Screen sharing application detected", 10));
    Display::printSuccess("Event queued: SCREEN_SHARE (Severity: 10)");

    processor.addEvent(MonitorEvent("TAB_SWITCH", "10:00:15", "Switched to external browser tab", 6));
    Display::printSuccess("Event queued: TAB_SWITCH (Severity: 6)");

    std::cout << std::endl;
    Display::printInfo("Total events in queue: " + std::to_string(processor.getPendingCount()));

    Display::printSubHeader("Step 2: View Pending Events");
    processor.showPendingEvents();

    Display::printSubHeader("Step 3: Processing Events (FIFO Order)");

    int processCount = 0;
    int maxProcess = 5;

    while (!processor.isEmpty() && processCount < maxProcess) {
        MonitorEvent event = processor.processNextEvent();

        std::string statusIcon;
        if (event.severity >= 8) {
            statusIcon = "\033[31m🚨 CRITICAL\033[0m";
        } else if (event.severity >= 5) {
            statusIcon = "\033[33m⚠️  WARNING\033[0m";
        } else {
            statusIcon = "\033[32m✓  NORMAL\033[0m";
        }

        std::cout << "  Processing → " << statusIcon;
        std::cout << " | " << event.eventType;
        std::cout << " | " << event.details;
        std::cout << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        processCount++;
    }

    std::cout << std::endl;
    Display::printInfo("Events processed: " + std::to_string(processor.getTotalProcessed()));
    Display::printInfo("Events remaining: " + std::to_string(processor.getPendingCount()));

    Display::printSubHeader("Step 4: Remaining Events After Processing");
    processor.showPendingEvents();

    Display::printDoubleSeparator();
    Display::printSuccess("Monitoring Stream Processor Module Demo Complete");
    Display::printDoubleSeparator();
}

void MonitoringStreamProcessor::runInteractive() {
    Display::printHeader("MODULE 3: Live Monitoring Stream (Queue)");
    Display::printInfo("Interactive Mode — Add and process monitoring events");
    Display::printSeparator();

    MonitoringStreamProcessor processor;

    processor.addEvent(MonitorEvent("WEBCAM_FRAME", "10:00:01", "Face detected - 1 person", 1));
    processor.addEvent(MonitorEvent("FACE_DETECTION", "10:00:07", "Multiple faces detected", 9));
    processor.addEvent(MonitorEvent("AUDIO_WARNING", "10:00:09", "Voice conversation detected", 8));
    Display::printSuccess("Pre-loaded 3 monitoring events into queue.");

    int choice = 0;
    std::string eventType, timestamp, details;
    int severity;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Add a monitoring event",
            "Process next event (dequeue)",
            "View all pending events",
            "Show queue statistics",
            "Back to Main Menu"
        };
        Display::printMenu("Monitoring Stream Processor", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter event type (e.g. WEBCAM_FRAME, TAB_SWITCH, AUDIO_WARNING): ";
            std::getline(std::cin, eventType);
            std::cout << "  Enter timestamp (e.g. 10:05:30): ";
            std::getline(std::cin, timestamp);
            std::cout << "  Enter details: ";
            std::getline(std::cin, details);
            std::cout << "  Enter severity (1-10): ";
            std::cin >> severity;
            processor.addEvent(MonitorEvent(eventType, timestamp, details, severity));
            Display::printSuccess("Event queued: " + eventType + " (Severity: " + std::to_string(severity) + ")");

        } else if (choice == 2) {
            if (processor.isEmpty()) {
                Display::printWarning("Queue is empty. No events to process.");
            } else {
                MonitorEvent event = processor.processNextEvent();
                std::string level = (event.severity >= 8) ? "CRITICAL" : (event.severity >= 5) ? "WARNING" : "NORMAL";
                Display::printSuccess("Processed: " + event.eventType + " | " + event.details + " | Level: " + level);
            }

        } else if (choice == 3) {
            processor.showPendingEvents();

        } else if (choice == 4) {
            Display::printInfo("Pending events: " + std::to_string(processor.getPendingCount()));
            Display::printInfo("Total processed: " + std::to_string(processor.getTotalProcessed()));

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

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

GradingDistributor::GradingDistributor() {
}

void GradingDistributor::addGrader(const std::string& name, const std::string& id) {
    Grader newGrader(id, name);
    graderHeap.push(newGrader);
}

void GradingDistributor::assignExam(const std::string& examId, const std::string& studentName) {
    if (graderHeap.empty()) {
        Display::printError("No graders available!");
        return;
    }

    Grader leastBusy = graderHeap.top();
    graderHeap.pop();

    std::string logEntry = examId + " (" + studentName + ") → " + leastBusy.name +
                           " [Load: " + std::to_string(leastBusy.currentLoad) + " → " +
                           std::to_string(leastBusy.currentLoad + 1) + "]";

    leastBusy.currentLoad++;
    graderHeap.push(leastBusy);

    assignmentLog.push_back(logEntry);

    std::cout << "  \033[32m✓\033[0m Assigned \033[1m" << examId
              << "\033[0m (" << studentName << ") → \033[36m" << leastBusy.name
              << "\033[0m (Load: " << leastBusy.currentLoad << ")" << std::endl;
}

void GradingDistributor::displayWorkload() {
    Display::printSubHeader("Grader Workload Distribution");

    std::priority_queue<Grader, std::vector<Grader>, std::greater<Grader>> tempHeap = graderHeap;

    int maxLoad = 0;
    std::vector<Grader> allGraders;

    while (!tempHeap.empty()) {
        Grader grader = tempHeap.top();
        tempHeap.pop();
        allGraders.push_back(grader);
        if (grader.currentLoad > maxLoad) {
            maxLoad = grader.currentLoad;
        }
    }

    for (int i = 0; i < (int)allGraders.size(); i++) {
        Grader grader = allGraders[i];

        std::string barColor;
        if (grader.currentLoad >= 5) {
            barColor = "\033[31m";
        } else if (grader.currentLoad >= 3) {
            barColor = "\033[33m";
        } else {
            barColor = "\033[32m";
        }

        std::string loadBar = "";
        for (int j = 0; j < grader.currentLoad; j++) {
            loadBar += "████";
        }

        std::cout << "  " << std::left << std::setw(18) << grader.name
                  << " │ " << grader.graderId
                  << " │ Load: " << std::setw(2) << grader.currentLoad
                  << " │ " << barColor << loadBar << "\033[0m" << std::endl;
    }

    std::cout << std::endl;
}

void GradingDistributor::displayAssignmentLog() {
    Display::printSubHeader("Assignment History");

    for (int i = 0; i < (int)assignmentLog.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << assignmentLog[i] << std::endl;
    }
    std::cout << std::endl;
}

int GradingDistributor::getGraderCount() {
    return graderHeap.size();
}

void GradingDistributor::runDemo() {
    Display::printHeader("MODULE 8: Smart Grading Distributor (Min-Heap)");

    Display::printInfo("WHY MIN-HEAP (priority_queue with greater<>)?");
    Display::printInfo("- O(1) access to the least-busy grader");
    Display::printInfo("- O(log n) rebalancing after each assignment");
    Display::printInfo("- Automatically maintains load-balanced distribution");
    Display::printInfo("- Minimizes grading workload imbalance");
    Display::printSeparator();

    GradingDistributor distributor;

    Display::printSubHeader("Step 1: Registering Graders");

    distributor.addGrader("Dr. Mehta", "GRD001");
    Display::printSuccess("Registered: Dr. Mehta (GRD001)");

    distributor.addGrader("Prof. Iyer", "GRD002");
    Display::printSuccess("Registered: Prof. Iyer (GRD002)");

    distributor.addGrader("Dr. Kapoor", "GRD003");
    Display::printSuccess("Registered: Dr. Kapoor (GRD003)");

    distributor.addGrader("Prof. Nair", "GRD004");
    Display::printSuccess("Registered: Prof. Nair (GRD004)");

    std::cout << std::endl;
    Display::printInfo("Total graders: " + std::to_string(distributor.getGraderCount()));

    Display::printSubHeader("Step 2: Assigning Exams (Auto Load-Balanced)");

    distributor.assignExam("EXAM001", "Aarav Sharma");
    distributor.assignExam("EXAM002", "Priya Patel");
    distributor.assignExam("EXAM003", "Rahul Kumar");
    distributor.assignExam("EXAM004", "Sneha Gupta");
    distributor.assignExam("EXAM005", "Vikram Singh");
    distributor.assignExam("EXAM006", "Ananya Reddy");
    distributor.assignExam("EXAM007", "Rohan Das");
    distributor.assignExam("EXAM008", "Kavya Joshi");
    distributor.assignExam("EXAM009", "Arjun Nair");
    distributor.assignExam("EXAM010", "Meera Rao");
    distributor.assignExam("EXAM011", "Siddharth Pillai");
    distributor.assignExam("EXAM012", "Ishaan Verma");

    Display::printSubHeader("Step 3: Grader Workload After Assignment");
    distributor.displayWorkload();

    Display::printSubHeader("Step 4: Assignment Log");
    distributor.displayAssignmentLog();

    Display::printSubHeader("Step 5: Adding More Exams");
    distributor.assignExam("EXAM013", "Nisha Tiwari");
    distributor.assignExam("EXAM014", "Aditya Bhatt");
    distributor.assignExam("EXAM015", "Tanvi Kulkarni");
    distributor.assignExam("EXAM016", "Dhruv Saxena");

    Display::printSubHeader("Step 6: Final Workload Distribution");
    distributor.displayWorkload();

    Display::printDoubleSeparator();
    Display::printSuccess("Grading Distributor Module Demo Complete");
    Display::printDoubleSeparator();
}

void GradingDistributor::runInteractive() {
    Display::printHeader("MODULE 8: Smart Grading Distributor (Min-Heap)");
    Display::printInfo("Interactive Mode — Register graders and assign exam workloads");
    Display::printSeparator();

    GradingDistributor distributor;

    distributor.addGrader("Dr. Mehta", "GRD001");
    distributor.addGrader("Prof. Iyer", "GRD002");
    distributor.addGrader("Dr. Kapoor", "GRD003");
    Display::printSuccess("Pre-loaded 3 graders into the min-heap.");

    int choice = 0;
    std::string name, id, examId, studentName;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Register a new grader",
            "Assign an exam to the least-busy grader",
            "Display grader workload distribution",
            "Display exam assignment history",
            "Back to Main Menu"
        };
        Display::printMenu("Grading Distributor", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            Display::printError("Invalid choice.");
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            std::cout << "  Enter Grader Name: ";
            std::getline(std::cin, name);
            std::cout << "  Enter Grader ID (e.g. GRD004): ";
            std::getline(std::cin, id);
            distributor.addGrader(name, id);
            Display::printSuccess("Registered grader: " + name + " (" + id + ")");

        } else if (choice == 2) {
            if (distributor.getGraderCount() == 0) {
                Display::printError("Cannot assign exams: No graders registered!");
                continue;
            }
            std::cout << "  Enter Exam ID (e.g. EXAM101): ";
            std::getline(std::cin, examId);
            std::cout << "  Enter Student Name: ";
            std::getline(std::cin, studentName);
            distributor.assignExam(examId, studentName);

        } else if (choice == 3) {
            distributor.displayWorkload();

        } else if (choice == 4) {
            distributor.displayAssignmentLog();

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}

const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN = "\033[36m";
const std::string WHITE = "\033[37m";
const std::string BG_BLUE = "\033[44m";
const std::string BG_MAGENTA = "\033[45m";

void Display::printHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << BOLD << CYAN;
    std::cout << "╔══════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  " << std::left << std::setw(60) << title << "║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << RESET;
}

void Display::printSubHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << BOLD << YELLOW;
    std::cout << "┌──────────────────────────────────────────────────────────────┐" << std::endl;
    std::cout << "│  " << std::left << std::setw(60) << title << "│" << std::endl;
    std::cout << "└──────────────────────────────────────────────────────────────┘" << std::endl;
    std::cout << RESET;
}

void Display::printSeparator() {
    std::cout << CYAN << "────────────────────────────────────────────────────────────────" << RESET << std::endl;
}

void Display::printDoubleSeparator() {
    std::cout << CYAN << "════════════════════════════════════════════════════════════════" << RESET << std::endl;
}

void Display::printSuccess(const std::string& message) {
    std::cout << GREEN << BOLD << "  ✓ " << RESET << GREEN << message << RESET << std::endl;
}

void Display::printError(const std::string& message) {
    std::cout << RED << BOLD << "  ✗ " << RESET << RED << message << RESET << std::endl;
}

void Display::printWarning(const std::string& message) {
    std::cout << YELLOW << BOLD << "  ⚠ " << RESET << YELLOW << message << RESET << std::endl;
}

void Display::printInfo(const std::string& message) {
    std::cout << BLUE << "  ℹ " << message << RESET << std::endl;
}

void Display::printMenu(const std::string& title, const std::vector<std::string>& options) {
    printHeader(title);
    std::cout << std::endl;
    for (int i = 0; i < (int)options.size(); i++) {
        std::cout << CYAN << "  [" << BOLD << WHITE << i + 1 << RESET << CYAN << "] " << RESET;
        std::cout << WHITE << options[i] << RESET << std::endl;
    }
    std::cout << std::endl;
    printSeparator();
}

void Display::pressEnterToContinue() {
    std::cout << std::endl;
    std::cout << YELLOW << "  Press Enter to continue..." << RESET;
    std::cin.ignore();
    std::cin.get();
}

void Display::printBanner() {
    std::cout << BOLD << MAGENTA << std::endl;
    std::cout << "  ╔═══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║     ███████╗██╗  ██╗ █████╗ ███╗   ███╗                   ║" << std::endl;
    std::cout << "  ║     ██╔════╝╚██╗██╔╝██╔══██╗████╗ ████║                   ║" << std::endl;
    std::cout << "  ║     █████╗   ╚███╔╝ ███████║██╔████╔██║                   ║" << std::endl;
    std::cout << "  ║     ██╔══╝   ██╔██╗ ██╔══██║██║╚██╔╝██║                   ║" << std::endl;
    std::cout << "  ║     ███████╗██╔╝ ██╗██║  ██║██║ ╚═╝ ██║                   ║" << std::endl;
    std::cout << "  ║     ╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝                   ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║      ██████╗ ██╗   ██╗ █████╗ ██████╗ ██████╗             ║" << std::endl;
    std::cout << "  ║     ██╔════╝ ██║   ██║██╔══██╗██╔══██╗██╔══██╗            ║" << std::endl;
    std::cout << "  ║     ██║  ███╗██║   ██║███████║██████╔╝██║  ██║            ║" << std::endl;
    std::cout << "  ║     ██║   ██║██║   ██║██╔══██║██╔══██╗██║  ██║            ║" << std::endl;
    std::cout << "  ║     ╚██████╔╝╚██████╔╝██║  ██║██║  ██║██████╔╝            ║" << std::endl;
    std::cout << "  ║      ╚═════╝  ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝             ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║     " << CYAN << "Online Exam Proctoring Anomaly Flag System" << MAGENTA << "            ║" << std::endl;
    std::cout << "  ║     " << WHITE << "Version 1.0 | DSA-Powered Security" << MAGENTA << "                    ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ╚═══════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << RESET << std::endl;
}

void Display::printTableHeader(const std::string& col1, const std::string& col2, const std::string& col3) {
    std::cout << BOLD << CYAN;
    std::cout << "  ┌────────────────────┬────────────────────┬────────────────────┐" << std::endl;
    std::cout << "  │ " << std::left << std::setw(19) << col1
              << "│ " << std::setw(19) << col2
              << "│ " << std::setw(19) << col3 << "│" << std::endl;
    std::cout << "  ├────────────────────┼────────────────────┼────────────────────┤" << std::endl;
    std::cout << RESET;
}

void Display::printTableRow(const std::string& col1, const std::string& col2, const std::string& col3) {
    std::cout << CYAN << "  │ " << RESET << WHITE
              << std::left << std::setw(19) << col1
              << CYAN << "│ " << RESET << WHITE
              << std::setw(19) << col2
              << CYAN << "│ " << RESET << WHITE
              << std::setw(19) << col3
              << CYAN << "│" << RESET << std::endl;
}
