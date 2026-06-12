#include "NetworkMonitor.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <queue>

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
