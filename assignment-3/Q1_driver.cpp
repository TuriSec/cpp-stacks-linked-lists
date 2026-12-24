#include "Q1.h"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    HotPotato game;
    std::string line;
    std::cout << "Commands: add <name>, remove <name>, pass <steps>, eliminate <count>, "
                 "play <count>, reverse, show, quit\n";
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;
        if (command == "quit") {
            break;
        } else if (command == "add" || command == "remove") {
            std::string name;
            std::getline(input >> std::ws, name);
            const bool success = command == "add" ? game.addPlayer(name)
                                                   : game.removePlayer(name);
            std::cout << (success ? "Done\n" : "Unable to " + command + " player\n");
        } else if (command == "pass" || command == "eliminate" || command == "play") {
            std::size_t count;
            if (!(input >> count) || count == 0) {
                std::cout << "Provide a positive count\n";
            } else if (command == "pass") {
                std::cout << (game.pass(count) ? "Passed\n" : "No players\n");
            } else if (command == "eliminate") {
                std::cout << (game.eliminate(count) ? "Eliminated\n" : "No players\n");
            } else {
                const std::string winner = game.playTournament(count);
                std::cout << (winner.empty() ? "No players\n" : "Winner: " + winner + "\n");
            }
        } else if (command == "reverse") {
            game.reverse();
            std::cout << "Circle reversed\n";
        } else if (command == "show") {
            game.display(std::cout);
        } else if (!command.empty()) {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}
