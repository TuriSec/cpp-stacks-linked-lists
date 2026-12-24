#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

class ExpressionParser {
public:
    explicit ExpressionParser(const std::string& text) : text_(text), position_(0) {}

    bool parse(long long& value) {
        try {
            value = expression();
            skipSpaces();
            return position_ == text_.size();
        } catch (...) {
            return false;
        }
    }

private:
    const std::string& text_;
    std::size_t position_;

    void skipSpaces() {
        while (position_ < text_.size() &&
               std::isspace(static_cast<unsigned char>(text_[position_]))) {
            ++position_;
        }
    }

    long long expression() {
        long long value = term();
        while (true) {
            skipSpaces();
            if (position_ == text_.size() ||
                (text_[position_] != '+' && text_[position_] != '-')) {
                return value;
            }
            const char operation = text_[position_++];
            const long long right = term();
            if (operation == '+') {
                if ((right > 0 && value > std::numeric_limits<long long>::max() - right) ||
                    (right < 0 && value < std::numeric_limits<long long>::min() - right)) {
                    throw 1;
                }
                value += right;
            } else {
                if ((right < 0 && value > std::numeric_limits<long long>::max() + right) ||
                    (right > 0 && value < std::numeric_limits<long long>::min() + right)) {
                    throw 1;
                }
                value -= right;
            }
        }
    }

    long long term() {
        long long value = factor();
        while (true) {
            skipSpaces();
            if (position_ == text_.size() ||
                (text_[position_] != '*' && text_[position_] != '/')) {
                return value;
            }
            const char operation = text_[position_++];
            const long long right = factor();
            if (operation == '*') {
                const long long maximum = std::numeric_limits<long long>::max();
                const long long minimum = std::numeric_limits<long long>::min();
                if ((value > 0 && ((right > 0 && value > maximum / right) ||
                                   (right < 0 && right < minimum / value))) ||
                    (value < 0 && ((right > 0 && value < minimum / right) ||
                                   (right < 0 && value < maximum / right)))) {
                    throw 1;
                }
                value *= right;
            } else {
                if (right == 0 ||
                    (value == std::numeric_limits<long long>::min() && right == -1)) {
                    throw 1;
                }
                value /= right;
            }
        }
    }

    long long factor() {
        skipSpaces();
        if (position_ == text_.size()) {
            throw 1;
        }
        if (text_[position_] == '+' || text_[position_] == '-') {
            const char sign = text_[position_++];
            const long long value = factor();
            if (sign == '-' && value == std::numeric_limits<long long>::min()) {
                throw 1;
            }
            return sign == '-' ? -value : value;
        }
        if (text_[position_] == '(') {
            ++position_;
            const long long value = expression();
            skipSpaces();
            if (position_ == text_.size() || text_[position_++] != ')') {
                throw 1;
            }
            return value;
        }
        const std::size_t start = position_;
        while (position_ < text_.size() &&
               std::isdigit(static_cast<unsigned char>(text_[position_]))) {
            ++position_;
        }
        if (start == position_) {
            throw 1;
        }
        std::istringstream input(text_.substr(start, position_ - start));
        long long value;
        input >> value;
        if (input.fail()) {
            throw 1;
        }
        return value;
    }
};

struct Call {
    std::string name;
    long long repetitions;
    bool enabled;
};

struct Function {
    std::vector<Call> calls;
};

std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool parseCall(const std::string& line, Call& call, std::string& error) {
    std::istringstream input(line);
    std::string keyword;
    input >> keyword >> call.name;
    if (keyword != "call" || call.name.empty()) {
        error = "expected: call <function> [repeat <integer expression>] [if true|false]";
        return false;
    }

    call.repetitions = 1;
    call.enabled = true;
    std::string token;
    while (input >> token) {
        if (token == "repeat") {
            std::string expression;
            std::string remaining;
            std::getline(input, remaining);
            remaining = trim(remaining);
            const std::size_t condition = remaining.find(" if ");
            if (condition != std::string::npos) {
                expression = trim(remaining.substr(0, condition));
                remaining = trim(remaining.substr(condition + 4));
            } else {
                expression = remaining;
                remaining.clear();
            }
            if (expression.empty() || !ExpressionParser(expression).parse(call.repetitions) ||
                call.repetitions < 0) {
                error = "invalid repeat expression";
                return false;
            }
            if (!remaining.empty()) {
                if (remaining == "true") {
                    call.enabled = true;
                } else if (remaining == "false") {
                    call.enabled = false;
                } else {
                    error = "condition must be true or false";
                    return false;
                }
            }
            return true;
        }
        if (token == "if") {
            std::string value;
            if (!(input >> value) || (value != "true" && value != "false")) {
                error = "condition must be true or false";
                return false;
            }
            call.enabled = value == "true";
            if (input >> token) {
                error = "unexpected text after condition";
                return false;
            }
            return true;
        }
        error = "unexpected call option: " + token;
        return false;
    }
    return true;
}

class Simulator {
public:
    Simulator(const std::map<std::string, Function>& functions, long long memoryLimit)
        : functions_(functions), memoryLimit_(memoryLimit), overflow_(false) {}

    void invoke(const Call& call) {
        if (!call.enabled) {
            return;
        }
        if (functions_.find(call.name) == functions_.end()) {
            std::cout << "Error: undefined function '" << call.name << "'\n";
            return;
        }
        for (long long i = 0; i < call.repetitions && !overflow_; ++i) {
            execute(call.name);
        }
    }

private:
    const std::map<std::string, Function>& functions_;
    long long memoryLimit_;
    bool overflow_;
    std::vector<std::string> stack_;
    std::set<std::string> reportedCycles_;

    void printStack(const std::string& action, const std::string& function) {
        std::cout << action << " " << function << " | stack:";
        if (stack_.empty()) {
            std::cout << " (empty)";
        } else {
            for (std::size_t i = 0; i < stack_.size(); ++i) {
                std::cout << (i == 0 ? " " : " -> ") << stack_[i];
            }
        }
        std::cout << '\n';
    }

    void execute(const std::string& name) {
        if (std::find(stack_.begin(), stack_.end(), name) != stack_.end()) {
            if (reportedCycles_.insert(name).second) {
                std::cout << "Error: circular dependency involving '" << name << "'\n";
            }
            return;
        }
        if (stack_.size() >= static_cast<std::size_t>(memoryLimit_)) {
            std::cout << "Error: stack overflow while calling '" << name << "'\n";
            overflow_ = true;
            return;
        }
        stack_.push_back(name);
        printStack("Push", name);
        const Function& function = functions_.find(name)->second;
        for (std::size_t i = 0; i < function.calls.size() && !overflow_; ++i) {
            invoke(function.calls[i]);
        }
        stack_.pop_back();
        printStack("Pop", name);
    }
};

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: q1 <input-file>\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Error: cannot open " << argv[1] << '\n';
        return 1;
    }

    long long memoryLimit = 0;
    std::map<std::string, Function> functions;
    std::vector<Call> topLevelCalls;
    std::string currentFunction;
    std::string line;
    std::size_t lineNumber = 0;
    bool valid = true;
    while (std::getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream input(line);
        std::string keyword;
        input >> keyword;
        if (keyword == "memory" && currentFunction.empty()) {
            std::string value;
            if (!(input >> value) || !(input >> std::ws).eof() ||
                !ExpressionParser(value).parse(memoryLimit) || memoryLimit <= 0) {
                std::cerr << "Line " << lineNumber << ": memory must be a positive integer\n";
                valid = false;
            }
        } else if (keyword == "function" && currentFunction.empty()) {
            std::string name;
            std::string extra;
            if (!(input >> name) || (input >> extra)) {
                std::cerr << "Line " << lineNumber << ": expected function <name>\n";
                valid = false;
            } else if (functions.find(name) != functions.end()) {
                std::cerr << "Line " << lineNumber << ": duplicate function '" << name << "'\n";
                valid = false;
            } else {
                functions[name] = Function();
                currentFunction = name;
            }
        } else if (keyword == "end" && !currentFunction.empty()) {
            std::string extra;
            if (input >> extra) {
                std::cerr << "Line " << lineNumber << ": unexpected text after end\n";
                valid = false;
            }
            currentFunction.clear();
        } else if (keyword == "call") {
            Call call;
            std::string error;
            if (!parseCall(line, call, error)) {
                std::cerr << "Line " << lineNumber << ": " << error << '\n';
                valid = false;
            } else if (currentFunction.empty()) {
                topLevelCalls.push_back(call);
            } else {
                functions[currentFunction].calls.push_back(call);
            }
        } else {
            std::cerr << "Line " << lineNumber << ": unexpected or misplaced statement\n";
            valid = false;
        }
    }
    if (!currentFunction.empty()) {
        std::cerr << "Error: function '" << currentFunction << "' is missing end\n";
        valid = false;
    }
    if (memoryLimit <= 0) {
        std::cerr << "Error: missing memory limit\n";
        valid = false;
    }
    if (!valid) {
        return 1;
    }

    std::cout << "Starting simulation (memory limit: " << memoryLimit << ")\n";
    Simulator simulator(functions, memoryLimit);
    for (std::size_t i = 0; i < topLevelCalls.size(); ++i) {
        simulator.invoke(topLevelCalls[i]);
    }
    std::cout << "Summary: " << functions.size() << " function(s), "
              << topLevelCalls.size() << " top-level call(s)\n";
    return 0;
}
