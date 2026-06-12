#ifndef IDENTITY_VERIFIER_H
#define IDENTITY_VERIFIER_H

#include <string>
#include <unordered_map>
#include "../models/Student.h"

class IdentityVerifier {
private:
    std::unordered_map<std::string, Student> studentById;
    std::unordered_map<std::string, Student> studentByRegistration;
    int totalStudents;

public:
    IdentityVerifier();

    void addStudent(const Student& student);
    bool verifyByStudentId(const std::string& id);
    bool verifyByRegistration(const std::string& regNumber);
    Student getStudentById(const std::string& id);
    Student getStudentByRegistration(const std::string& regNumber);
    void displayAllStudents();
    int getTotalStudents();

    static void runDemo();
    static void runInteractive();
};

#endif
