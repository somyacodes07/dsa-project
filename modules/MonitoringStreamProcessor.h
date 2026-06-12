#ifndef MONITORING_STREAM_PROCESSOR_H
#define MONITORING_STREAM_PROCESSOR_H

#include <queue>
#include "../models/MonitorEvent.h"

class MonitoringStreamProcessor {
private:
    std::queue<MonitorEvent> eventQueue;
    int totalProcessed;

public:
    MonitoringStreamProcessor();

    void addEvent(const MonitorEvent& event);
    MonitorEvent processNextEvent();
    void showPendingEvents();
    int getPendingCount();
    int getTotalProcessed();
    bool isEmpty();

    static void runDemo();
    static void runInteractive();
};

#endif
