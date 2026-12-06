
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <vector>
#include <set>

int first() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        // format is
        /*
        #.#.#
        .....
        #.#.#
        .....
        #.#.#
        */
        
        // there will be as many rows as columns

        std::string line;
        std::getline(newfile, line);
        int grid_size = line.size();

        std::vector<std::vector<char>> grid;

        std::vector<char> vector_line(line.begin(), line.end());
        grid.push_back(vector_line);

        while (std::getline(newfile, line)) {
            std::vector<char> vector_line(line.begin(), line.end());
            grid.push_back(vector_line);
        }

        size_t numSquares = 0;
        for (int x = 0; x < grid_size; x++) {
            for (int y = 0; y < grid_size; y++) {
                if (grid[y][x] == '#') {
                    // always look to the right
                    for (int dx = x + 1; dx < grid_size; dx++) {
                        // possible candidate
                        if (grid[y][dx] == '#') {
                            int size = dx - x;
                            if (y + size >= grid_size) // out of bound
                                continue;

                            // not out of bound, so check if get two other #
                            if (grid[y + size][x] == '#' && grid[y + size][dx] == '#')
                                numSquares++;
                        }
                    }
                }
                    
            }
        }
        std::cout << "Num Squares: " << numSquares << std::endl;
    }

    return 0;
}

int second() {
    std::fstream newfile;
    newfile.open("input.txt", std::ios::in);
    if (newfile.is_open()) {
        std::string line;
        std::getline(newfile, line);
        int grid_size = line.size();

        std::vector<std::vector<char>> grid;

        std::vector<char> vector_line(line.begin(), line.end());
        grid.push_back(vector_line);

        while (std::getline(newfile, line)) {
            std::vector<char> vector_line(line.begin(), line.end());
            grid.push_back(vector_line);
        }

        struct square {
            std::pair<int, int> topLeft;
            std::pair<int, int> topRight;
            std::pair<int, int> bottomLeft;
            std::pair<int, int> bottomRight;

            bool operator<(const square& other) const {
                return std::tie(topLeft, topRight, bottomLeft, bottomRight) < std::tie(other.topLeft, other.topRight, other.bottomLeft, other.bottomRight);
            }
        };

        std::set<square> allSquares;

        size_t numSquares = 0;
        for (int y = 0; y < grid_size; y++) {
            for (int x = 0; x < grid_size; x++) {
                if (grid[y][x] == '#') {
                    // always look to the right and down, because now we have rotation
                    for (int dy = y; dy < grid_size; dy++) {
                        for (int dx = x; dx < grid_size; dx++) {
                            if (dx == x && dy == y) continue;

                            // possible candidate
                            if (grid[dy][dx] == '#') {
                                /*
                                ..#....
                                ....#..
                                .#....#
                                ...#...
                                #....#.
                                ..#....
                                ....#..
                                */

                                // so my logic is to find the second match, which we just did
                                // we moved to the right and possibly bottom to find it
                                int move_right = dx - x;
                                int move_bottom = dy - y;

                                // now after moving right and bottom, we need to move bottom and left
                                int target3y = dy + move_right;
                                int target3x = dx - move_bottom;

                                // now after moving bottom and left, we need to move left and up
                                int target4y = target3y - move_bottom;
                                int target4x = target3x - move_right;

                                if (target3x < 0 || target3x >= grid_size || target3y < 0 || target3y >= grid_size) {
                                    continue;
                                }
                                if (grid[target3y][target3x] != '#')
                                    continue;
                              

                                if (target4x < 0 || target4x >= grid_size || target4y < 0 || target4y >= grid_size) {
                                    continue;
                                }
                                if (grid[target4y][target4x] != '#')
                                    continue;

                                square sq;
                                sq.topLeft = std::pair<int, int>(x, y);
                                sq.topRight = std::pair<int, int>(dx, dy);
                                sq.bottomRight = std::pair<int, int>(target3x, target3y);
                                sq.bottomLeft = std::pair<int, int>(target4x, target4y);

                                
                                if (allSquares.count(sq) > 0) {
                                    continue;
                                }
                                allSquares.insert(sq);

                                // rotate once
                                auto temp = sq.topLeft;
                                sq.topLeft = sq.topRight;
                                sq.topRight = sq.bottomRight;
                                sq.bottomRight = sq.bottomLeft;
                                sq.bottomLeft = temp;
                                allSquares.insert(sq);

                                temp = sq.topLeft;
                                sq.topLeft = sq.topRight;
                                sq.topRight = sq.bottomRight;
                                sq.bottomRight = sq.bottomLeft;
                                sq.bottomLeft = temp;
                                allSquares.insert(sq);

                                temp = sq.topLeft;
                                sq.topLeft = sq.topRight;
                                sq.topRight = sq.bottomRight;
                                sq.bottomRight = sq.bottomLeft;
                                sq.bottomLeft = temp;
                                allSquares.insert(sq);

                                numSquares++;
                            }

                        }
                    }
                }

            }
        }
        std::cout << "Num Squares: " << numSquares << std::endl;
    }

    return 0;
}

int main() {
    first();
    second();
}


