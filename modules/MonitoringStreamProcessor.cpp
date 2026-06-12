#include "MonitoringStreamProcessor.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <thread>
#include <chrono>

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
