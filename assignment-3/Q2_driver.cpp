#include "Q2.h"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    BrowserTabs tabs;
    std::string line;
    std::cout << "Commands: open <title>, close, close-right, switch <position>, "
                 "reorder <from> <to>, show, quit\n";
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;
        if (command == "quit") {
            break;
        } else if (command == "open") {
            std::string title;
            std::getline(input >> std::ws, title);
            std::cout << (tabs.openTab(title) ? "Tab opened\n" : "Title is required\n");
        } else if (command == "close") {
            std::cout << (tabs.closeCurrent() ? "Tab closed\n" : "No tabs\n");
        } else if (command == "close-right") {
            std::cout << "Closed " << tabs.closeRight() << " tab(s)\n";
        } else if (command == "switch") {
            std::size_t position;
            if (input >> position && tabs.switchTo(position)) {
                std::cout << "Switched to tab " << position << '\n';
            } else {
                std::cout << "Invalid tab position\n";
            }
        } else if (command == "reorder") {
            std::size_t fromPosition;
            std::size_t toPosition;
            if (input >> fromPosition >> toPosition &&
                tabs.reorder(fromPosition, toPosition)) {
                std::cout << "Tabs reordered\n";
            } else {
                std::cout << "Invalid tab position(s)\n";
            }
        } else if (command == "show") {
            tabs.display(std::cout);
        } else if (!command.empty()) {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}
