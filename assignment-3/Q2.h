#ifndef ASSIGNMENT_3_BROWSER_TABS_H
#define ASSIGNMENT_3_BROWSER_TABS_H

#include <cstddef>
#include <iosfwd>
#include <string>

class BrowserTabs {
public:
    BrowserTabs();
    ~BrowserTabs();

    BrowserTabs(const BrowserTabs&) = delete;
    BrowserTabs& operator=(const BrowserTabs&) = delete;

    bool openTab(const std::string& title);
    bool closeCurrent();
    std::size_t closeRight();
    bool switchTo(std::size_t position);
    bool reorder(std::size_t fromPosition, std::size_t toPosition);
    void display(std::ostream& output) const;
    std::size_t size() const;
    std::string currentTab() const;

private:
    struct Node {
        explicit Node(const std::string& tabTitle);
        std::string title;
        Node* previous;
        Node* next;
    };

    Node* nodeAt(std::size_t position) const;
    Node* head_;
    Node* current_;
    std::size_t size_;
};

#endif
