#include "Q2.h"

#include <ostream>

BrowserTabs::Node::Node(const std::string& tabTitle)
    : title(tabTitle), previous(this), next(this) {}

BrowserTabs::BrowserTabs() : head_(NULL), current_(NULL), size_(0) {}

BrowserTabs::~BrowserTabs() {
    if (head_ == NULL) {
        return;
    }
    Node* node = head_->next;
    while (node != head_) {
        Node* next = node->next;
        delete node;
        node = next;
    }
    delete head_;
}

bool BrowserTabs::openTab(const std::string& title) {
    if (title.empty()) {
        return false;
    }
    Node* node = new Node(title);
    if (head_ == NULL) {
        head_ = current_ = node;
    } else {
        node->previous = current_;
        node->next = current_->next;
        current_->next->previous = node;
        current_->next = node;
        current_ = node;
    }
    ++size_;
    return true;
}

bool BrowserTabs::closeCurrent() {
    if (current_ == NULL) {
        return false;
    }
    Node* closed = current_;
    if (size_ == 1) {
        head_ = current_ = NULL;
    } else {
        closed->previous->next = closed->next;
        closed->next->previous = closed->previous;
        if (head_ == closed) {
            head_ = closed->next;
        }
        current_ = closed->next;
    }
    delete closed;
    --size_;
    return true;
}

std::size_t BrowserTabs::closeRight() {
    if (current_ == NULL || size_ < 2) {
        return 0;
    }
    std::size_t closedCount = 0;
    Node* node = current_->next;
    while (node != head_) {
        Node* next = node->next;
        delete node;
        --size_;
        ++closedCount;
        node = next;
    }
    current_->next = head_;
    head_->previous = current_;
    return closedCount;
}

BrowserTabs::Node* BrowserTabs::nodeAt(std::size_t position) const {
    if (position == 0 || position > size_) {
        return NULL;
    }
    Node* node = head_;
    for (std::size_t i = 1; i < position; ++i) {
        node = node->next;
    }
    return node;
}

bool BrowserTabs::switchTo(std::size_t position) {
    Node* node = nodeAt(position);
    if (node == NULL) {
        return false;
    }
    current_ = node;
    return true;
}

bool BrowserTabs::reorder(std::size_t fromPosition, std::size_t toPosition) {
    Node* moving = nodeAt(fromPosition);
    if (moving == NULL || toPosition == 0 || toPosition > size_) {
        return false;
    }
    if (fromPosition == toPosition || size_ < 2) {
        return true;
    }

    if (moving == head_) {
        head_ = moving->next;
    }
    moving->previous->next = moving->next;
    moving->next->previous = moving->previous;
    --size_;

    if (toPosition == 1) {
        Node* oldHead = head_;
        moving->previous = oldHead->previous;
        moving->next = oldHead;
        oldHead->previous->next = moving;
        oldHead->previous = moving;
        head_ = moving;
    } else {
        Node* before = nodeAt(toPosition - 1);
        moving->previous = before;
        moving->next = before->next;
        before->next->previous = moving;
        before->next = moving;
    }
    ++size_;
    return true;
}

void BrowserTabs::display(std::ostream& output) const {
    output << "Tabs:";
    if (head_ == NULL) {
        output << " (none)\n";
        return;
    }
    Node* node = head_;
    do {
        output << (node == current_ ? " [" : " ") << node->title
               << (node == current_ ? "]" : "");
        node = node->next;
    } while (node != head_);
    output << '\n';
}

std::size_t BrowserTabs::size() const {
    return size_;
}

std::string BrowserTabs::currentTab() const {
    return current_ == NULL ? "" : current_->title;
}
