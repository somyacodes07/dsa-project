#include "ConnectionHealth.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <queue>
#include <climits>
#include <algorithm>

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
