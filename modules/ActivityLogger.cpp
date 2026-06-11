#include "ActivityLogger.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <thread>
#include <chrono>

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
