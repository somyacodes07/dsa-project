#ifndef STUDENT_H
#define STUDENT_H

#include <string>

struct Student {
    std::string studentId;
    std::string name;
    std::string registrationNumber;
    std::string email;
    int suspicionScore;

    Student() {
        studentId = "";
        name = "";
        registrationNumber = "";
        email = "";
        suspicionScore = 0;
    }

    Student(std::string id, std::string name, std::string regNum, std::string email) {
        this->studentId = id;
        this->name = name;
        this->registrationNumber = regNum;
        this->email = email;
        this->suspicionScore = 0;
    }
};

#endif
