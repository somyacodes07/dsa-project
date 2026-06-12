#ifndef CONNECTION_HEALTH_H
#define CONNECTION_HEALTH_H

#include <string>
#include <vector>
#include <unordered_map>
#include "../include/GraphEdge.h"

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
