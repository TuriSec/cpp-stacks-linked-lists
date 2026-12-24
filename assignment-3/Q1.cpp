#include "Q1.h"

#include <ostream>

HotPotato::Node::Node(const std::string& playerName) : name(playerName), next(this) {}

HotPotato::HotPotato() : head_(NULL), current_(NULL), size_(0) {}

HotPotato::~HotPotato() {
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

bool HotPotato::addPlayer(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    Node* node = new Node(name);
    if (head_ == NULL) {
        head_ = current_ = node;
    } else {
        Node* tail = head_;
        while (tail->next != head_) {
            tail = tail->next;
        }
        tail->next = node;
        node->next = head_;
    }
    ++size_;
    return true;
}

bool HotPotato::removePlayer(const std::string& name) {
    if (head_ == NULL) {
        return false;
    }
    Node* previous = head_;
    while (previous->next != head_ && previous->next->name != name) {
        previous = previous->next;
    }
    Node* target = previous->next;
    if (target->name != name) {
        return false;
    }
    if (size_ == 1) {
        delete target;
        head_ = current_ = NULL;
        size_ = 0;
        return true;
    }
    previous->next = target->next;
    if (target == head_) {
        head_ = target->next;
    }
    if (target == current_) {
        current_ = target->next;
    }
    delete target;
    --size_;
    return true;
}

bool HotPotato::pass(std::size_t steps) {
    if (current_ == NULL) {
        return false;
    }
    steps %= size_;
    while (steps-- > 0) {
        current_ = current_->next;
    }
    return true;
}

bool HotPotato::eliminate(std::size_t count) {
    if (current_ == NULL || count == 0) {
        return false;
    }
    pass((count - 1) % size_);
    Node* eliminated = current_;
    if (size_ == 1) {
        head_ = current_ = NULL;
    } else {
        Node* previous = eliminated;
        while (previous->next != eliminated) {
            previous = previous->next;
        }
        previous->next = eliminated->next;
        if (head_ == eliminated) {
            head_ = eliminated->next;
        }
        current_ = eliminated->next;
    }
    delete eliminated;
    --size_;
    return true;
}

std::string HotPotato::playTournament(std::size_t count) {
    if (count == 0) {
        return "";
    }
    while (size_ > 1) {
        eliminate(count);
    }
    return current_ == NULL ? "" : current_->name;
}

void HotPotato::reverse() {
    if (size_ < 2) {
        return;
    }
    Node* previous = head_;
    Node* node = head_->next;
    while (node != head_) {
        Node* next = node->next;
        node->next = previous;
        previous = node;
        node = next;
    }
    head_->next = previous;
    head_ = previous;
}

void HotPotato::display(std::ostream& output) const {
    output << "Players:";
    if (head_ == NULL) {
        output << " (none)\n";
        return;
    }
    Node* node = head_;
    do {
        output << (node == current_ ? " [" : " ") << node->name
               << (node == current_ ? "]" : "");
        node = node->next;
    } while (node != head_);
    output << '\n';
}

std::size_t HotPotato::size() const {
    return size_;
}

std::string HotPotato::currentPlayer() const {
    return current_ == NULL ? "" : current_->name;
}
