#ifndef ASSIGNMENT_3_HOT_POTATO_H
#define ASSIGNMENT_3_HOT_POTATO_H

#include <cstddef>
#include <iosfwd>
#include <string>

class HotPotato {
public:
    HotPotato();
    ~HotPotato();

    HotPotato(const HotPotato&) = delete;
    HotPotato& operator=(const HotPotato&) = delete;

    bool addPlayer(const std::string& name);
    bool removePlayer(const std::string& name);
    bool pass(std::size_t steps);
    bool eliminate(std::size_t count);
    std::string playTournament(std::size_t count);
    void reverse();
    void display(std::ostream& output) const;
    std::size_t size() const;
    std::string currentPlayer() const;

private:
    struct Node {
        explicit Node(const std::string& playerName);
        std::string name;
        Node* next;
    };

    Node* head_;
    Node* current_;
    std::size_t size_;
};

#endif
