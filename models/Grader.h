#ifndef GRADER_H
#define GRADER_H

#include <string>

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
