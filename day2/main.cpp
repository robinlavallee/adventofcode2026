
#include <iostream>
#include <array>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <vector>

int get_move(int current_code, int next_code) {
    int move = (next_code - current_code + 6) % 6;
    if (move == 0) {
        move = 6;
    }
    return move;
}

int first() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        std::string line;

        getline(newfile, line);

        // this feels like a modulo question
        std::vector<int> coded;
        int current = 0;
        int current_code = current % 6;

        for (int i = 0; i < line.size(); i++) {
            switch (line[i]) {
                case 'r':
                    coded.push_back(0);
                    break;
                case 'o':
                    coded.push_back(1);
                    break;
                case 'y':
                    coded.push_back(2);
                    break;
                case 'g':
                    coded.push_back(3);
                    break;
                case 'b':
                    coded.push_back(4);
                    break;
                case 'v':
                    coded.push_back(5);
                    break;
            }
        }

        // 012345012345012345
        // if you are at 0 
        //   and you get 0, move by 6
        //   and you get 1, move by 1
        //   and you get 2, move by 2
        //   and you get 3, move by 3
        //   and you get 4, move by 4
        //   and you get 5, move by 5
        // if you are at 1
        //   and you get 0, move by 5
        //   and you get 1, move by 6
        //   and you get 2, move by 1
        //   and you get 3, move by 2
        //   and you get 4, move by 3
        //   and you get 5, move by 4

        // so what's the general formula? if you are at x and you get y, move by (y - x + 6) % 6

        for (int i = 0; i < coded.size(); i++) {
            int move = get_move(current_code, coded[i]);
            current += move;
            current_code = current % 6;
        }
        
        printf("Final position: %d\n", current);
    }
    
    return 0;
}

int second() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        std::string line;

        getline(newfile, line);

        // this feels like a modulo question
        std::map<int, int> coded_freq;

        for (int i = 0; i < line.size(); i++) {
            int val;

            switch (line[i]) {
            case 'r':
                val = 0;
                break;
            case 'o':
                val = 1;
                break;
            case 'y':
                val = 2;
                break;
            case 'g':
                val = 3;
                break;
            case 'b':
                val = 4;
                break;
            case 'v':
                val = 5;
                break;
            }

            if (coded_freq.find(val) == coded_freq.end()) {
                coded_freq[val] = 1;
            }
            else {
                coded_freq[val]++;
            }
        }

        int current = 0;
        int current_code = current % 6;

        // ok, so we need to look into the bag and basically check each one and see what they give

        while (coded_freq.size() > 0) {
            int best_move = 0;
            int best_code = -1;

            for (auto const& [code, freq] : coded_freq) {
                int move = get_move(current_code, code);
                if (move > best_move) {
                    best_move = move;
                    best_code = code;
                }
            }

            current += best_move;
            current_code = current % 6;

            coded_freq[best_code]--;
            if (coded_freq[best_code] == 0) {
                coded_freq.erase(best_code);
            }
        }

        printf("Final position: %d\n", current);
    }
    return 0;
}

int main() {
    first();
    second();
}


