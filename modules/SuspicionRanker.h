#ifndef SUSPICION_RANKER_H
#define SUSPICION_RANKER_H

#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

struct SuspicionEntry {
    std::string studentId;
    std::string studentName;
    int suspicionScore;

    bool operator<(const SuspicionEntry& other) const {
        return suspicionScore < other.suspicionScore;
    }
};

class SuspicionRanker {
private:
    std::unordered_map<std::string, SuspicionEntry> studentScores;

public:
    SuspicionRanker();

    void addSuspicionScore(const std::string& studentId, const std::string& name, int score);
    void updateSuspicionScore(const std::string& studentId, int additionalScore, const std::string& reason);
    void displayRanking();
    SuspicionEntry getMostSuspicious();
    int getStudentCount();

    static void runDemo();
    static void runInteractive();
};

#endif
