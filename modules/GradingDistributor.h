#ifndef GRADING_DISTRIBUTOR_H
#define GRADING_DISTRIBUTOR_H

#include <string>
#include <vector>
#include <queue>
#include "../models/Grader.h"

class GradingDistributor {
private:
    std::priority_queue<Grader, std::vector<Grader>, std::greater<Grader>> graderHeap;
    std::vector<std::string> assignmentLog;

public:
    GradingDistributor();

    void addGrader(const std::string& name, const std::string& id);
    void assignExam(const std::string& examId, const std::string& studentName);
    void displayWorkload();
    void displayAssignmentLog();
    int getGraderCount();

    static void runDemo();
    static void runInteractive();
};

#endif
