#ifndef ACTIVITY_LOGGER_H
#define ACTIVITY_LOGGER_H

#include <string>
#include "../include/ActivityNode.h"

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
