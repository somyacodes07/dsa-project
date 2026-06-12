#include "GradingDistributor.h"
#include "../utils/DisplayHelper.h"
#include <iostream>
#include <iomanip>

GradingDistributor::GradingDistributor() {
}

void GradingDistributor::addGrader(const std::string& name, const std::string& id) {
    Grader newGrader(id, name);
    graderHeap.push(newGrader);
}

void GradingDistributor::assignExam(const std::string& examId, const std::string& studentName) {
    if (graderHeap.empty()) {
        Display::printError("No graders available!");
        return;
    }

    Grader leastBusy = graderHeap.top();
    graderHeap.pop();

    std::string logEntry = examId + " (" + studentName + ") → " + leastBusy.name +
                           " [Load: " + std::to_string(leastBusy.currentLoad) + " → " +
                           std::to_string(leastBusy.currentLoad + 1) + "]";

    leastBusy.currentLoad++;
    graderHeap.push(leastBusy);

    assignmentLog.push_back(logEntry);

    std::cout << "  \033[32m✓\033[0m Assigned \033[1m" << examId
              << "\033[0m (" << studentName << ") → \033[36m" << leastBusy.name
              << "\033[0m (Load: " << leastBusy.currentLoad << ")" << std::endl;
}

void GradingDistributor::displayWorkload() {
    Display::printSubHeader("Grader Workload Distribution");

    std::priority_queue<Grader, std::vector<Grader>, std::greater<Grader>> tempHeap = graderHeap;

    int maxLoad = 0;
    std::vector<Grader> allGraders;

    while (!tempHeap.empty()) {
        Grader grader = tempHeap.top();
        tempHeap.pop();
        allGraders.push_back(grader);
        if (grader.currentLoad > maxLoad) {
            maxLoad = grader.currentLoad;
        }
    }

    for (int i = 0; i < (int)allGraders.size(); i++) {
        Grader grader = allGraders[i];

        std::string barColor;
        if (grader.currentLoad >= 5) {
            barColor = "\033[31m";
        } else if (grader.currentLoad >= 3) {
            barColor = "\033[33m";
        } else {
            barColor = "\033[32m";
        }

        std::string loadBar = "";
        for (int j = 0; j < grader.currentLoad; j++) {
            loadBar += "████";
        }

        std::cout << "  " << std::left << std::setw(18) << grader.name
                  << " │ " << grader.graderId
                  << " │ Load: " << std::setw(2) << grader.currentLoad
                  << " │ " << barColor << loadBar << "\033[0m" << std::endl;
    }

    std::cout << std::endl;
}

void GradingDistributor::displayAssignmentLog() {
    Display::printSubHeader("Assignment History");

    for (int i = 0; i < (int)assignmentLog.size(); i++) {
        std::cout << "  " << (i + 1) << ". " << assignmentLog[i] << std::endl;
    }
    std::cout << std::endl;
}

int GradingDistributor::getGraderCount() {
    return graderHeap.size();
}

void GradingDistributor::runDemo() {
    Display::printHeader("MODULE 8: Smart Grading Distributor (Min-Heap)");

    Display::printInfo("WHY MIN-HEAP (priority_queue with greater<>)?");
    Display::printInfo("- O(1) access to the least-busy grader");
    Display::printInfo("- O(log n) rebalancing after each assignment");
    Display::printInfo("- Automatically maintains load-balanced distribution");
    Display::printInfo("- Minimizes grading workload imbalance");
    Display::printSeparator();

    GradingDistributor distributor;

    Display::printSubHeader("Step 1: Registering Graders");

    distributor.addGrader("Dr. Mehta", "GRD001");
    Display::printSuccess("Registered: Dr. Mehta (GRD001)");

    distributor.addGrader("Prof. Iyer", "GRD002");
    Display::printSuccess("Registered: Prof. Iyer (GRD002)");

    distributor.addGrader("Dr. Kapoor", "GRD003");
    Display::printSuccess("Registered: Dr. Kapoor (GRD003)");

    distributor.addGrader("Prof. Nair", "GRD004");
    Display::printSuccess("Registered: Prof. Nair (GRD004)");

    std::cout << std::endl;
    Display::printInfo("Total graders: " + std::to_string(distributor.getGraderCount()));

    Display::printSubHeader("Step 2: Assigning Exams (Auto Load-Balanced)");

    distributor.assignExam("EXAM001", "Aarav Sharma");
    distributor.assignExam("EXAM002", "Priya Patel");
    distributor.assignExam("EXAM003", "Rahul Kumar");
    distributor.assignExam("EXAM004", "Sneha Gupta");
    distributor.assignExam("EXAM005", "Vikram Singh");
    distributor.assignExam("EXAM006", "Ananya Reddy");
    distributor.assignExam("EXAM007", "Rohan Das");
    distributor.assignExam("EXAM008", "Kavya Joshi");
    distributor.assignExam("EXAM009", "Arjun Nair");
    distributor.assignExam("EXAM010", "Meera Rao");
    distributor.assignExam("EXAM011", "Siddharth Pillai");
    distributor.assignExam("EXAM012", "Ishaan Verma");

    Display::printSubHeader("Step 3: Grader Workload After Assignment");
    distributor.displayWorkload();

    Display::printSubHeader("Step 4: Assignment Log");
    distributor.displayAssignmentLog();

    Display::printSubHeader("Step 5: Adding More Exams");
    distributor.assignExam("EXAM013", "Nisha Tiwari");
    distributor.assignExam("EXAM014", "Aditya Bhatt");
    distributor.assignExam("EXAM015", "Tanvi Kulkarni");
    distributor.assignExam("EXAM016", "Dhruv Saxena");

    Display::printSubHeader("Step 6: Final Workload Distribution");
    distributor.displayWorkload();

    Display::printDoubleSeparator();
    Display::printSuccess("Grading Distributor Module Demo Complete");
    Display::printDoubleSeparator();
}
