
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <vector>



int first() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        std::string line;

        std::map<int, int> frequency_map;

        while (getline(newfile, line)) {
            int value = std::stoi(line);

            if (frequency_map.find(value) != frequency_map.end()) {
                frequency_map[value]++;
            } else {
                frequency_map[value] = 1;
            }
        }

        int max_values[3] = { 0, 0, 0 };
        int max_frequencies[3] = { 0, 0, 0 };

        for (const auto& pair : frequency_map) {
            int value = pair.first;
            int frequency = pair.second;
            for (int i = 0; i < 3; i++) {
                if (frequency > max_frequencies[i]) {
                    for (int j = 2; j > i; j--) {
                        max_values[j] = max_values[j - 1];
                        max_frequencies[j] = max_frequencies[j - 1];
                    }
                    max_values[i] = value;
                    max_frequencies[i] = frequency;
                    break;
                }
            }
        }

        int multiplication = max_values[0] * max_values[1] * max_values[2];
        std::cout << multiplication << std::endl;
        
    }
    
    return 0;
}

int second() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        std::string line;

        std::map<int, int> frequency_map;

        while (getline(newfile, line)) {
            int value = std::stoi(line);

            if (frequency_map.find(value) != frequency_map.end()) {
                frequency_map[value]++;
            }
            else {
                frequency_map[value] = 1;
            }
        }

        int max_values[3] = { 0, 0, 0 };
        int max_frequencies[3] = { INT_MAX, INT_MAX, INT_MAX };

        for (const auto& pair : frequency_map) {
            int value = pair.first;
            int frequency = pair.second;
            for (int i = 0; i < 3; i++) {
                if (frequency < max_frequencies[i]) {
                    for (int j = 2; j > i; j--) {
                        max_values[j] = max_values[j - 1];
                        max_frequencies[j] = max_frequencies[j - 1];
                    }
                    max_values[i] = value;
                    max_frequencies[i] = frequency;
                    break;
                }
            }
        }

        int multiplication = max_values[0] * max_values[1] * max_values[2];
        std::cout << multiplication << std::endl;
    }

    return 0;
}

int main() {
    first();
    second();
}


