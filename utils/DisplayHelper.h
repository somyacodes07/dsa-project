#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H

#include <string>
#include <vector>

namespace Display {

    void printHeader(const std::string& title);
    void printSubHeader(const std::string& title);
    void printSeparator();
    void printDoubleSeparator();

    void printSuccess(const std::string& message);
    void printError(const std::string& message);
    void printWarning(const std::string& message);
    void printInfo(const std::string& message);

    void printMenu(const std::string& title, const std::vector<std::string>& options);
    void pressEnterToContinue();

    void printBanner();

    void printTableRow(const std::string& col1, const std::string& col2, const std::string& col3);
    void printTableHeader(const std::string& col1, const std::string& col2, const std::string& col3);

}

#endif
