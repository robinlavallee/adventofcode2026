#include <iostream>
#include <string>
#include <set>
#include <vector>

int min_instructions(const std::string& line) {
    // try all possible strings length
    for (int i = 0; i < line.size(); ++i) {
        std::string possible_string = line.substr(0, i+1);

        bool failed = false;
        for (int substring_index = 0; substring_index < i+1; substring_index++) {
            char test_value = line[substring_index];
            for (int mirror_index = substring_index + possible_string.size(); mirror_index < line.size(); mirror_index += possible_string.size()) {
                if (test_value == '?') {
                    if (line[mirror_index] == '?') {
                        continue;
                    } else {
                        test_value = line[mirror_index];
                    }
                } else {
                    if (line[mirror_index] == '?') {
                        continue;
                    }

                    if (line[mirror_index] == test_value) {
                        continue;
                    } else {
                        failed = true;
                        break;
                    }
                }
            }
            if (failed) {
                break;
            }
        }

        if (!failed) {
            return i+1;
        }
    }


    return 0;
}

void day4() {
    FILE* file = fopen("day4_input.txt", "rt");
    if (!file) {
        std::cerr << "Error opening file" << std::endl;
        return;
    }

    int total_minimum = 0;
    std::string full_line;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        std::string line(buffer);
        line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
        line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
        printf("Line: %s", line.c_str());
        full_line += line;

        int minimum = min_instructions(line);
        printf(", cost: %d\n", minimum);
        total_minimum += minimum;
    }

    printf("Total cost: %d\n", total_minimum);

    // part2 is the same, just one giant barcode
    int minimum = min_instructions(full_line);
    printf("Part2: %d\n", minimum);

    fclose(file);
}