#ifndef NETWORK_MONITOR_H
#define NETWORK_MONITOR_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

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
