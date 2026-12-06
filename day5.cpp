#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <set>
#include <vector>

struct Token {
    enum class Operation {
        Digit,
        Multiply,
        Divide,
        Transform,
        Octal,
        Backspace,
    };

    Operation op;
    int a, b;
    std::string raw;

    Token(const std::string& string) {
        if (string == "[oct]") {
            op = Operation::Octal;
        } else if (string == "[bksp]") {
            op = Operation::Backspace;
        } else if (string[1] == '*') {
            op = Operation::Multiply;
            a = std::stoi(string.substr(2, 1));
        } else if (string[1] == '/') {
            op = Operation::Divide;
            a = std::stoi(string.substr(2, 1));
        } else if (string[2] == '-') {
            op = Operation::Transform;
            a = std::stoi(string.substr(1, 1));
            b = std::stoi(string.substr(4, 1));
        } else {
            op = Operation::Digit;
            a = std::stoi(string.substr(1, 1));
        }

        raw = string;
    }
};

int to_octal(int n) {
    std::string octal;

    if (n == 0) {
        return 0;
    }
    
    while (n > 0) {
        octal += std::to_string(n % 8);
        n /= 8;
    }

    std::reverse(octal.begin(), octal.end());
    return std::stoi(octal);
}

int transform(int display, Token token) {
    std::string display_string = std::to_string(display);
    std::string a_string = std::to_string(token.a);
    std::string b_string = std::to_string(token.b);

    int possible_result;

    switch (token.op) {
        case Token::Operation::Octal:
            possible_result = to_octal(display);
            break;
        case Token::Operation::Backspace:
            if (display_string.size() > 0) {
                display_string = display_string.substr(0, display_string.size() - 1);
            }
            if (display_string.empty()) {
                possible_result = 0;
            } else {
                possible_result = std::stoi(display_string);
            }
            break;
        case Token::Operation::Multiply:
            possible_result = display * token.a;
            break;
        case Token::Operation::Divide:
            possible_result = display / token.a;
            break;
        case Token::Operation::Transform:
            std::replace(display_string.begin(), display_string.end(), a_string[0], b_string[0]);
            possible_result = std::stoi(display_string);
            break;
        case Token::Operation::Digit:
            display_string += a_string;
            possible_result = std::stoi(display_string);
            break;
    }

    if (possible_result > 9999) {
        return display;
    } else {
        return possible_result;
    }
}

void press_any(const int display, std::set<int>& all_displays, int depth, const std::vector<Token>& tokens, std::vector<Token> bread_crumb, const int max_depth) {
    for (auto& token : tokens) {
        int new_display = transform(display, token);

        if (new_display == display) // operation was useless, just continue
            continue;

        if (all_displays.count(new_display) == 0) {
            all_displays.insert(new_display);

            std::vector<Token> full_bread = bread_crumb;
            full_bread.push_back(token);
            // printf("%d: ", new_display);
            // for (const auto& crumb : full_bread) {
            //     printf("%s", crumb.raw.c_str());
            // }
            // printf("\n");
        } else {
            continue;
        }
        
        // the problem is we are going depth first right now
        if (depth < max_depth) {
            std::vector<Token> full_bread = bread_crumb;
            full_bread.push_back(token);
            press_any(new_display, all_displays, depth + 1, tokens, full_bread, max_depth);
        }
    }
}

void day5() {
    std::ifstream file("day5_input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file" << std::endl;
        return;
    }

    // int test = to_octal(123);
    // test = to_octal(173);
    // test = to_octal(0);

    std::vector<std::string> str_tokens;
    std::string str_token;

    while (file >> str_token) {
        str_tokens.push_back(str_token);
    }

    std::vector<Token> tokens;
    for (std::string token : str_tokens) {
        printf("Token: %s\n", token.c_str());
        tokens.push_back(token);
    }

    std::queue<int> candidates;
    std::set<int> valids;
    candidates.push(0);
    valids.insert(0);
    while (!candidates.empty()) {
        int candidate = candidates.front();
        candidates.pop();
        for (const auto& token : tokens) {
            int local_candidate = transform(candidate, token);
            if (valids.count(local_candidate) == 0) {
                printf("Going from %d to %d using %s\n", candidate, local_candidate, token.raw.c_str());
                valids.insert(local_candidate);
                candidates.push(local_candidate);
            }
        }
    }
    
    long long totalSum = 0;
    for (int valid : valids) {
        totalSum += valid;
    }

    printf("Part 2 sum: %lld\n", totalSum);
}