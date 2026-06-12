#include "IdentityVerifier.h"
#include "../utils/DisplayHelper.h"
#include <iostream>

IdentityVerifier::IdentityVerifier() {
    totalStudents = 0;
}

void IdentityVerifier::addStudent(const Student& student) {
    studentById[student.studentId] = student;
    studentByRegistration[student.registrationNumber] = student;
    totalStudents++;
}

bool IdentityVerifier::verifyByStudentId(const std::string& id) {
    return studentById.find(id) != studentById.end();
}

bool IdentityVerifier::verifyByRegistration(const std::string& regNumber) {
    return studentByRegistration.find(regNumber) != studentByRegistration.end();
}

Student IdentityVerifier::getStudentById(const std::string& id) {
    return studentById[id];
}

Student IdentityVerifier::getStudentByRegistration(const std::string& regNumber) {
    return studentByRegistration[regNumber];
}

void IdentityVerifier::displayAllStudents() {
    Display::printSubHeader("All Registered Students");

    Display::printTableHeader("Student ID", "Name", "Reg Number");

    for (auto it = studentById.begin(); it != studentById.end(); it++) {
        Student student = it->second;
        Display::printTableRow(student.studentId, student.name, student.registrationNumber);
    }

    std::cout << "\033[36m  └────────────────────┴────────────────────┴────────────────────┘\033[0m" << std::endl;
    std::cout << std::endl;
    Display::printInfo("Total registered students: " + std::to_string(totalStudents));
}

int IdentityVerifier::getTotalStudents() {
    return totalStudents;
}

void IdentityVerifier::runDemo() {
    Display::printHeader("MODULE 4: Student Identity Verification (Hash Map)");

    Display::printInfo("WHY HASH MAP (unordered_map)?");
    Display::printInfo("- O(1) average-case lookup by key");
    Display::printInfo("- Dual maps enable search by Student ID or Registration Number");
    Display::printInfo("- Instant verification during exam check-in");
    Display::printInfo("- Scales efficiently with thousands of students");
    Display::printSeparator();

    IdentityVerifier verifier;

    Display::printSubHeader("Step 1: Registering Students");

    verifier.addStudent(Student("STU001", "Aarav Sharma", "REG2024001", "aarav@university.edu"));
    Display::printSuccess("Registered: Aarav Sharma (STU001 / REG2024001)");

    verifier.addStudent(Student("STU002", "Priya Patel", "REG2024002", "priya@university.edu"));
    Display::printSuccess("Registered: Priya Patel (STU002 / REG2024002)");

    verifier.addStudent(Student("STU003", "Rahul Kumar", "REG2024003", "rahul@university.edu"));
    Display::printSuccess("Registered: Rahul Kumar (STU003 / REG2024003)");

    verifier.addStudent(Student("STU004", "Sneha Gupta", "REG2024004", "sneha@university.edu"));
    Display::printSuccess("Registered: Sneha Gupta (STU004 / REG2024004)");

    verifier.addStudent(Student("STU005", "Vikram Singh", "REG2024005", "vikram@university.edu"));
    Display::printSuccess("Registered: Vikram Singh (STU005 / REG2024005)");

    verifier.addStudent(Student("STU006", "Ananya Reddy", "REG2024006", "ananya@university.edu"));
    Display::printSuccess("Registered: Ananya Reddy (STU006 / REG2024006)");

    std::cout << std::endl;
    Display::printInfo("Total students registered: " + std::to_string(verifier.getTotalStudents()));

    Display::printSubHeader("Step 2: Verifying by Student ID");

    std::vector<std::string> idsToVerify = {"STU001", "STU003", "STU999", "STU005"};

    for (int i = 0; i < (int)idsToVerify.size(); i++) {
        bool verified = verifier.verifyByStudentId(idsToVerify[i]);
        if (verified) {
            Student student = verifier.getStudentById(idsToVerify[i]);
            Display::printSuccess("VERIFIED: " + idsToVerify[i] + " → " + student.name);
        } else {
            Display::printError("FAILED: " + idsToVerify[i] + " → Student not found!");
        }
    }

    Display::printSubHeader("Step 3: Verifying by Registration Number");

    std::vector<std::string> regsToVerify = {"REG2024002", "REG2024006", "REG2024099"};

    for (int i = 0; i < (int)regsToVerify.size(); i++) {
        bool verified = verifier.verifyByRegistration(regsToVerify[i]);
        if (verified) {
            Student student = verifier.getStudentByRegistration(regsToVerify[i]);
            Display::printSuccess("VERIFIED: " + regsToVerify[i] + " → " + student.name);
        } else {
            Display::printError("FAILED: " + regsToVerify[i] + " → Registration not found!");
        }
    }

    Display::printSubHeader("Step 4: Display All Students");
    verifier.displayAllStudents();

    Display::printDoubleSeparator();
    Display::printSuccess("Identity Verification Module Demo Complete");
    Display::printDoubleSeparator();
}

void IdentityVerifier::runInteractive() {
    Display::printHeader("MODULE 4: Student Identity Verification (Hash Map)");
    Display::printInfo("Interactive Mode — Register and verify students");
    Display::printSeparator();

    IdentityVerifier verifier;

    verifier.addStudent(Student("STU001", "Aarav Sharma", "REG2024001", "aarav@university.edu"));
    verifier.addStudent(Student("STU002", "Priya Patel", "REG2024002", "priya@university.edu"));
    verifier.addStudent(Student("STU003", "Rahul Kumar", "REG2024003", "rahul@university.edu"));
    Display::printSuccess("Pre-loaded 3 students into the system.");

    int choice = 0;
    std::string id, name, regNum, email;

    while (true) {
        std::cout << std::endl;
        std::vector<std::string> options = {
            "Register a new student",
            "Verify by Student ID",
            "Verify by Registration Number",
            "Display all students",
            "Back to Main Menu"
        };
        Display::printMenu("Identity Verifier", options);
        std::cout << "  Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cin.ignore();
            std::cout << "  Enter Student ID (e.g. STU004): ";
            std::getline(std::cin, id);
            std::cout << "  Enter Full Name: ";
            std::getline(std::cin, name);
            std::cout << "  Enter Registration Number (e.g. REG2024004): ";
            std::getline(std::cin, regNum);
            std::cout << "  Enter Email: ";
            std::getline(std::cin, email);
            verifier.addStudent(Student(id, name, regNum, email));
            Display::printSuccess("Registered: " + name + " (" + id + " / " + regNum + ")");

        } else if (choice == 2) {
            std::cout << "  Enter Student ID to verify: ";
            std::cin >> id;
            if (verifier.verifyByStudentId(id)) {
                Student student = verifier.getStudentById(id);
                Display::printSuccess("VERIFIED: " + id + " -> " + student.name + " (" + student.registrationNumber + ")");
            } else {
                Display::printError("FAILED: " + id + " -> Student not found in system!");
            }

        } else if (choice == 3) {
            std::cout << "  Enter Registration Number to verify: ";
            std::cin >> regNum;
            if (verifier.verifyByRegistration(regNum)) {
                Student student = verifier.getStudentByRegistration(regNum);
                Display::printSuccess("VERIFIED: " + regNum + " -> " + student.name + " (" + student.studentId + ")");
            } else {
                Display::printError("FAILED: " + regNum + " -> Registration not found in system!");
            }

        } else if (choice == 4) {
            verifier.displayAllStudents();

        } else if (choice == 5) {
            break;

        } else {
            Display::printError("Invalid choice. Try again.");
        }
    }
}
