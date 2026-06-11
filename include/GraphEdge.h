#ifndef GRAPH_EDGE_H
#define GRAPH_EDGE_H

#include <string>

struct GraphEdge {
    std::string destination;
    int weight;

    GraphEdge(std::string destination, int weight) {
        this->destination = destination;
        this->weight = weight;
    }
};

#endif
