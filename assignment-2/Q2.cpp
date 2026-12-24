#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct OpeningBracket {
    char value;
    std::size_t line;
    std::size_t column;
};

bool isOpening(char value) {
    return value == '(' || value == '[' || value == '{';
}

bool matches(char opening, char closing) {
    return (opening == '(' && closing == ')') ||
           (opening == '[' && closing == ']') ||
           (opening == '{' && closing == '}');
}

char expectedClosing(char opening) {
    if (opening == '(') return ')';
    if (opening == '[') return ']';
    return '}';
}

void report(std::size_t line, std::size_t column, const std::string& message) {
    std::cout << "Line " << line << ", column " << column << ": " << message << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: q2 <source-file>\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Error: cannot open " << argv[1] << '\n';
        return 1;
    }

    std::vector<OpeningBracket> stack;
    std::string text;
    std::size_t lineNumber = 0;
    std::size_t maximumDepth = 0;
    std::size_t matchedPairs = 0;
    bool inBlockComment = false;
    bool hasErrors = false;

    while (std::getline(file, text)) {
        ++lineNumber;
        std::size_t first = text.find_first_not_of(" \t\r");
        if (!inBlockComment && first != std::string::npos && text[first] == '#') {
            continue;
        }

        bool inString = false;
        bool inCharacter = false;
        bool escaped = false;
        bool inLineComment = false;
        for (std::size_t i = 0; i < text.size(); ++i) {
            const char current = text[i];
            const char next = i + 1 < text.size() ? text[i + 1] : '\0';
            const std::size_t column = i + 1;

            if (inLineComment) break;
            if (inBlockComment) {
                if (current == '*' && next == '/') {
                    inBlockComment = false;
                    ++i;
                }
                continue;
            }
            if (inString || inCharacter) {
                if (escaped) {
                    escaped = false;
                } else if (current == '\\') {
                    escaped = true;
                } else if ((inString && current == '"') ||
                           (inCharacter && current == '\'')) {
                    inString = false;
                    inCharacter = false;
                }
                continue;
            }
            if (current == '/' && next == '/') {
                inLineComment = true;
            } else if (current == '/' && next == '*') {
                inBlockComment = true;
                ++i;
            } else if (current == '"') {
                inString = true;
            } else if (current == '\'') {
                inCharacter = true;
            } else if (isOpening(current)) {
                stack.push_back(OpeningBracket{current, lineNumber, column});
                if (stack.size() > maximumDepth) {
                    maximumDepth = stack.size();
                }
            } else if (current == ')' || current == ']' || current == '}') {
                if (stack.empty()) {
                    report(lineNumber, column, std::string("unmatched closing '") + current + "'");
                    hasErrors = true;
                } else if (!matches(stack.back().value, current)) {
                    report(lineNumber, column,
                           std::string("mismatched closing '") + current +
                               "'; expected '" + expectedClosing(stack.back().value) + "'");
                    hasErrors = true;
                } else {
                    stack.pop_back();
                    ++matchedPairs;
                }
            }
        }
    }

    for (std::size_t i = 0; i < stack.size(); ++i) {
        report(stack[i].line, stack[i].column,
               std::string("unclosed '") + stack[i].value + "'");
        hasErrors = true;
    }

    std::cout << "Maximum nesting depth: " << maximumDepth << '\n';
    std::cout << "Matched pairs: " << matchedPairs << '\n';
    std::cout << (hasErrors ? "Result: unbalanced\n" : "Result: balanced\n");
    return hasErrors ? 2 : 0;
}
