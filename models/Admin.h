#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <vector>

struct AdminUser {
    std::string username;
    std::string password;
    std::string role;
    std::string fullName;

    AdminUser() {
        username = "";
        password = "";
        role = "";
        fullName = "";
    }

    AdminUser(std::string user, std::string pass, std::string role, std::string name) {
        this->username = user;
        this->password = pass;
        this->role = role;
        this->fullName = name;
    }
};

class AuthSystem {
private:
    std::vector<AdminUser> registeredUsers;
    AdminUser currentUser;
    bool loggedIn;

public:
    AuthSystem() {
        loggedIn = false;
        registeredUsers.push_back(AdminUser("admin", "examguard2026", "Administrator", "Dr. Rajesh Kumar"));
        registeredUsers.push_back(AdminUser("proctor", "monitor123", "Proctor", "Prof. Anita Desai"));
        registeredUsers.push_back(AdminUser("examcell", "exam@456", "Exam Cell", "Amit Verma"));
    }

    bool login(const std::string& username, const std::string& password) {
        for (int i = 0; i < (int)registeredUsers.size(); i++) {
            if (registeredUsers[i].username == username && registeredUsers[i].password == password) {
                currentUser = registeredUsers[i];
                loggedIn = true;
                return true;
            }
        }
        return false;
    }

    void logout() {
        loggedIn = false;
        currentUser = AdminUser();
    }

    bool isLoggedIn() { return loggedIn; }
    std::string getCurrentUsername() { return currentUser.username; }
    std::string getCurrentRole() { return currentUser.role; }
    std::string getCurrentFullName() { return currentUser.fullName; }
};

#endif
