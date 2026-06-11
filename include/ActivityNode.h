#ifndef ACTIVITY_NODE_H
#define ACTIVITY_NODE_H

#include <string>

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
