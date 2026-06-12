#include "DisplayHelper.h"
#include <iostream>
#include <iomanip>

const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN = "\033[36m";
const std::string WHITE = "\033[37m";
const std::string BG_BLUE = "\033[44m";
const std::string BG_MAGENTA = "\033[45m";

void Display::printHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << BOLD << CYAN;
    std::cout << "╔══════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  " << std::left << std::setw(60) << title << "║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << RESET;
}

void Display::printSubHeader(const std::string& title) {
    std::cout << std::endl;
    std::cout << BOLD << YELLOW;
    std::cout << "┌──────────────────────────────────────────────────────────────┐" << std::endl;
    std::cout << "│  " << std::left << std::setw(60) << title << "│" << std::endl;
    std::cout << "└──────────────────────────────────────────────────────────────┘" << std::endl;
    std::cout << RESET;
}

void Display::printSeparator() {
    std::cout << CYAN << "────────────────────────────────────────────────────────────────" << RESET << std::endl;
}

void Display::printDoubleSeparator() {
    std::cout << CYAN << "════════════════════════════════════════════════════════════════" << RESET << std::endl;
}

void Display::printSuccess(const std::string& message) {
    std::cout << GREEN << BOLD << "  ✓ " << RESET << GREEN << message << RESET << std::endl;
}

void Display::printError(const std::string& message) {
    std::cout << RED << BOLD << "  ✗ " << RESET << RED << message << RESET << std::endl;
}

void Display::printWarning(const std::string& message) {
    std::cout << YELLOW << BOLD << "  ⚠ " << RESET << YELLOW << message << RESET << std::endl;
}

void Display::printInfo(const std::string& message) {
    std::cout << BLUE << "  ℹ " << message << RESET << std::endl;
}

void Display::printMenu(const std::string& title, const std::vector<std::string>& options) {
    printHeader(title);
    std::cout << std::endl;
    for (int i = 0; i < (int)options.size(); i++) {
        std::cout << CYAN << "  [" << BOLD << WHITE << i + 1 << RESET << CYAN << "] " << RESET;
        std::cout << WHITE << options[i] << RESET << std::endl;
    }
    std::cout << std::endl;
    printSeparator();
}

void Display::pressEnterToContinue() {
    std::cout << std::endl;
    std::cout << YELLOW << "  Press Enter to continue..." << RESET;
    std::cin.ignore();
    std::cin.get();
}

void Display::printBanner() {
    std::cout << BOLD << MAGENTA << std::endl;
    std::cout << "  ╔═══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║     ███████╗██╗  ██╗ █████╗ ███╗   ███╗                   ║" << std::endl;
    std::cout << "  ║     ██╔════╝╚██╗██╔╝██╔══██╗████╗ ████║                   ║" << std::endl;
    std::cout << "  ║     █████╗   ╚███╔╝ ███████║██╔████╔██║                   ║" << std::endl;
    std::cout << "  ║     ██╔══╝   ██╔██╗ ██╔══██║██║╚██╔╝██║                   ║" << std::endl;
    std::cout << "  ║     ███████╗██╔╝ ██╗██║  ██║██║ ╚═╝ ██║                   ║" << std::endl;
    std::cout << "  ║     ╚══════╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝                   ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║      ██████╗ ██╗   ██╗ █████╗ ██████╗ ██████╗             ║" << std::endl;
    std::cout << "  ║     ██╔════╝ ██║   ██║██╔══██╗██╔══██╗██╔══██╗            ║" << std::endl;
    std::cout << "  ║     ██║  ███╗██║   ██║███████║██████╔╝██║  ██║            ║" << std::endl;
    std::cout << "  ║     ██║   ██║██║   ██║██╔══██║██╔══██╗██║  ██║            ║" << std::endl;
    std::cout << "  ║     ╚██████╔╝╚██████╔╝██║  ██║██║  ██║██████╔╝            ║" << std::endl;
    std::cout << "  ║      ╚═════╝  ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝             ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ║     " << CYAN << "Online Exam Proctoring Anomaly Flag System" << MAGENTA << "            ║" << std::endl;
    std::cout << "  ║     " << WHITE << "Version 1.0 | DSA-Powered Security" << MAGENTA << "                    ║" << std::endl;
    std::cout << "  ║                                                           ║" << std::endl;
    std::cout << "  ╚═══════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << RESET << std::endl;
}

void Display::printTableHeader(const std::string& col1, const std::string& col2, const std::string& col3) {
    std::cout << BOLD << CYAN;
    std::cout << "  ┌────────────────────┬────────────────────┬────────────────────┐" << std::endl;
    std::cout << "  │ " << std::left << std::setw(19) << col1
              << "│ " << std::setw(19) << col2
              << "│ " << std::setw(19) << col3 << "│" << std::endl;
    std::cout << "  ├────────────────────┼────────────────────┼────────────────────┤" << std::endl;
    std::cout << RESET;
}

void Display::printTableRow(const std::string& col1, const std::string& col2, const std::string& col3) {
    std::cout << CYAN << "  │ " << RESET << WHITE
              << std::left << std::setw(19) << col1
              << CYAN << "│ " << RESET << WHITE
              << std::setw(19) << col2
              << CYAN << "│ " << RESET << WHITE
              << std::setw(19) << col3
              << CYAN << "│" << RESET << std::endl;
}
