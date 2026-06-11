#ifndef MONITOR_EVENT_H
#define MONITOR_EVENT_H

#include <string>

struct MonitorEvent {
    std::string eventType;
    std::string timestamp;
    std::string details;
    int severity;

    MonitorEvent() {
        eventType = "";
        timestamp = "";
        details = "";
        severity = 0;
    }

    MonitorEvent(std::string type, std::string time, std::string details, int severity) {
        this->eventType = type;
        this->timestamp = time;
        this->details = details;
        this->severity = severity;
    }
};

#endif
