#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <queue>
#include <string>
#include <set>
#include <vector>


std::map<int, std::set<int>> adj_map;
std::set<int> lights;

int num_connections(int id) {
    auto it = adj_map.find(id);
    if (it == adj_map.end()) {
        return 0;
    } else {
        return (*it).second.size();
    }
}

bool is_corner(int id) {
    return num_connections(id) == 2;
}

bool is_wall(int id) {
    return num_connections(id) == 3;
}

int find_one_corner() {
    for (auto it = adj_map.begin(); it != adj_map.end(); ++it) {
        if (num_connections((*it).first) == 2) {
            return (*it).first;
        }
    }

    return -1;
}

std::set<int> get_neighbors(int id) {
    auto it = adj_map.find(id);
    if (it == adj_map.end()) {
        std::set<int> empty;
        return empty;
    } else {
        return (*it).second;
    }
}

// given two points, find common neighbor for them, if any
std::set<int> common_neighbors(int id1, int id2) {
    auto n1 = get_neighbors(id1);
    auto n2 = get_neighbors(id2);

    std::set<int> result;
    std::set_intersection(n1.begin(), n1.end(), n2.begin(), n2.end(), std::inserter(result, result.begin()));
    return result;
}

// given a corner, find the path to the next corner
std::vector<int> corner_to_corner(int id, bool first) {
    // assume id is a corner, otherwise this will explode
    std::vector<int> wall;
    wall.push_back(id);
    
    int next;
    if (first) 
        next = *adj_map[id].begin();
    else
        next = *std::next(adj_map[id].begin());
    
    wall.push_back(next);
    while (!is_corner(next)) {
        auto neighbors = get_neighbors(next);
        for (int neighbor : neighbors) {
            if (std::find(wall.begin(), wall.end(), neighbor) != wall.end()) { 
                continue; // we would be going back, so ignore that
            }
            if (is_wall(neighbor) || is_corner(neighbor)) {
                wall.push_back(neighbor);
                next = neighbor;
                break;
            }
        }
    }

    return wall;
}

std::vector<int> find_all_corners() {
    std::vector<int> corners;

    for (const auto& [id, _] : adj_map) {
        if (is_corner(id)) {
            corners.push_back(id);
        }
    }

    return corners;
}

struct Corners {
    int topLeft=-1;
    int topRight=-1;
    int bottomRight=-1; 
    int bottomLeft=-1;
};

struct Sides {
    std::vector<int> top, right, bottom, left;
};

struct GridCoordinate {
    int wallIndex = -1; // 0 = top, 1 = right, 2 = bottom, 3 = left
    int depth = -1; // 0 = outer, 1 = one more ... n = middle
    int pos = -1; // 0 = corner, 1 = next element on the wall, ... n = other corner
};
GridCoordinate one, two, three, secret; // secret is 2026

void set_corners_and_sides(Corners& corners, Sides& sides) {
    if (corners.topLeft == -1) { // only if not provided
        corners.topLeft = find_one_corner();
    }
    auto wall = corner_to_corner(corners.topLeft, true);
    if (corners.topRight != -1) { // provided corner, force it
        if (wall.back() != corners.topRight) {
            wall = corner_to_corner(corners.topLeft, false);
        }
    }
    corners.topRight = wall.back();
    sides.top = wall;
    printf("Top side: ");
    for (int id : wall) {
        printf("%d ", id);
    }
    printf("\n");

    wall = corner_to_corner(corners.topRight, true);
    if (wall.back() == corners.topLeft) // no need to handle provided corner anymore since there is only one direction possible now
        wall = corner_to_corner(corners.topRight, false);
    corners.bottomRight = wall.back();
    sides.right = wall;
    printf("Right side: ");
    for (int id : wall) {
        printf("%d ", id);
    }
    printf("\n");

    wall = corner_to_corner(corners.bottomRight, true);
    if (wall.back() == corners.topRight)
        wall = corner_to_corner(corners.bottomRight, false);
    corners.bottomLeft = wall.back();
    sides.bottom = wall;
    printf("Bottom side: ");
    for (int id : wall) {
        printf("%d ", id);
    }
    printf("\n");

    wall = corner_to_corner(corners.bottomLeft, true);
    if (wall.back() != corners.topLeft)
        wall = corner_to_corner(corners.bottomLeft, false);
    sides.left = wall;
    printf("Left side: ");
    for (int id : wall) {
        printf("%d ", id);
    }
    printf("\n");
}

void erase_sides(Sides sides) {

    printf("Erasing top side\n");
    for (auto id : sides.top) {
        printf("Erasing %d\n", id);
        adj_map.erase(id);
        for (auto& [_, conn] : adj_map) {
            auto it = conn.find(id);
            if (it != conn.end()) {
                conn.erase(it);
            }
        }
    }

    printf("Erasing right side\n");
    for (auto id : sides.right) {
        printf("Erasing %d\n", id);
        adj_map.erase(id);
        for (auto& [_, conn] : adj_map) {
            auto it = conn.find(id);
            if (it != conn.end()) {
                conn.erase(it);
            }
        }
    }

    printf("Erasing bottom side\n");
    for (auto id : sides.bottom) {
        printf("Erasing %d\n", id);
        adj_map.erase(id);
        for (auto& [_, conn] : adj_map) {
            auto it = conn.find(id);
            if (it != conn.end()) {
                conn.erase(it);
            }
        }
    }

    printf("Erasing left side\n");
    for (auto id : sides.left) {
        printf("Erasing %d\n", id);
        adj_map.erase(id);
        for (auto& [_, conn] : adj_map) {
            auto it = conn.find(id);
            if (it != conn.end()) {
                conn.erase(it);
            }
        }
    }
}

bool has_all_coordinates() {
    return one.pos != -1 && two.pos != -1 && three.pos != -1 && secret.pos != -1;
}

void maybe_set_coordinates(int depth, const Sides& sides) {
    const std::vector<int>* side_ptr;

    for (int wall_index = 0; wall_index < 4; ++wall_index) {
        if (wall_index == 0) {
            side_ptr = &sides.top;
        } else if (wall_index == 1) {
            side_ptr = &sides.right;
        } else if (wall_index == 2) {
            side_ptr = &sides.bottom;
        } else {
            side_ptr = &sides.left;
        }

        int pos = 0;
        for (int id : *side_ptr) {
            if (id == 1) {
                printf("Found ID 1 at depth %d, pos %d, wall_index %d\n", depth, pos, wall_index);
                one.depth = depth;
                one.pos = pos;
                one.wallIndex = wall_index;
            } else if (id == 2) {
                printf("Found ID 2 at depth %d, pos %d, wall_index %d\n", depth, pos, wall_index);
                two.depth = depth;
                two.pos = pos;
                two.wallIndex = wall_index; 
            } else if (id == 3) {
                printf("Found ID 3 at depth %d, pos %d, wall_index %d\n", depth, pos, wall_index);
                three.depth = depth;
                three.pos = pos;
                three.wallIndex = wall_index; 
            } else if (id == 2026) {
                printf("Found ID 2026 at depth %d, pos %d, wall_index %d\n", depth, pos, wall_index);
                secret.depth = depth;
                secret.pos = pos;
                secret.wallIndex = wall_index; 
            }
            pos++;
        }
    }
}

std::vector<Corners> all_grid_corners;
std::vector<Sides> all_grid_sides;

void print_coordinates(std::string prefix, GridCoordinate coordinate) {
    int size = all_grid_sides[0].top.size();
    
    int x, y;
    switch (coordinate.wallIndex) {
        case 0: // top
            x = coordinate.depth + coordinate.pos;
            y = coordinate.depth;
            break;
        case 1: // right
            x = size - 1 - coordinate.depth;
            y = coordinate.depth + coordinate.pos;
            break;
        case 2: // bottom
            x = size - 1 - coordinate.depth - coordinate.pos;
            y = size - 1 - coordinate.depth;
            break;
        case 3: // left
            x = coordinate.depth;
            y = size - 1 - coordinate.depth - coordinate.pos;
            break;
    }
    printf("%s: (%d, %d)\n", prefix.c_str(), x, y);
}

std::map<int, int> id_dist; // map id to the distance
int dist(int from, int to) {
    //std::set<int> visited; // not sure we need visited
    std::queue<int> to_process;
    to_process.push(to);
    id_dist[to] = 0;
    while (!to_process.empty()) {
        int current = to_process.front();
        int current_dist = id_dist[current];
        to_process.pop();
        //visited.insert(current);
        auto neighbors = get_neighbors(current);
        for (auto neighbor : neighbors) {
            auto it = id_dist.find(neighbor);
            if (it == id_dist.end() || current_dist + 1 < (*it).second) {
                id_dist[neighbor] = current_dist + 1;
                to_process.push(neighbor);
            }
        }
    }

    return id_dist[from];
}

void day6() {
    std::ifstream file("day6_input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // 5-7,6,2

        int from;
        sscanf(line.c_str(), "%d", &from);
        auto pos = line.find("-");

        // after that is comma separated list
        int to;
        char comma;
        std::stringstream ss(line.substr(pos+1));
        while (ss >> to) {
            printf("Mapping %d to %d\n", from, to);
            if (adj_map.find(from) == adj_map.end()) {
                std::set<int> to_set;
                to_set.insert(to);
                adj_map[from] = to_set;
            } else {
                adj_map[from].insert(to);
            }

            if (adj_map.find(to) == adj_map.end()) {
                std::set<int> from_set;
                from_set.insert(from);
                adj_map[to] = from_set;
            } else {
                adj_map[to].insert(from);
            }
            
            lights.insert(from);
            lights.insert(to);
            ss >> comma;
        }
    }

    auto all_corners = find_all_corners();
    for (int id : all_corners) {
        printf("Corner: %d\n", id);
    }

    // so we have to find the middle element.
    // the middle element is the one we can find all lights with the least amount of steps
    int bestLight = -1;
    int bestStep = INT_MAX;

    for (auto it = lights.cbegin(); it != lights.end(); ++it) {
        std::set<int> visited;
        std::queue<int> to_check;
        
        int step = 0;
        to_check.push(*it);
        visited.insert(*it);
        bool done=false;
        while (!to_check.empty()) {
            step++;

            if (visited.size() == lights.size()) {
                done = true;
                break;
            }

            int candidate = to_check.front();
            to_check.pop();

            auto adjit = adj_map.find(candidate);
            // every light has at least one connection, by problem description
            auto adjacents = (*adjit).second;

            for (int adj : adjacents) {
                if (visited.count(adj) == 0) {
                    visited.insert(adj);
                    to_check.push(adj);
                }
            }
        }

        if (done) {
            if (step < bestStep) {
                bestStep = step;
                bestLight = *it;
            }
            continue;
        }
    }

    printf("Middle light is: %d\n", bestLight);

    // part2 PLAN B
    // we know all 4 corners
    // Choose one corner arbitrary as TOP-LEFT and find TOP-RIGHT corner
    // then use djikstra's algorithm to find all other coordinates
    Corners corners;
    corners.topLeft = all_corners[0];
    int line_dist = dist(corners.topLeft, all_corners[1]);
    corners.topRight = all_corners[1];
    if (line_dist != 40) {
        line_dist = dist(corners.topLeft, all_corners[2]);
        assert(line_dist == 40);
        corners.topRight = all_corners[2];
    }

    int dist = id_dist[corners.topLeft];
    assert(dist == 40);
    int current = corners.topLeft;
    assert(41*41 == lights.size());
    std::set<int> visited;
    visited.insert(current);
    for (int y = 0; y < 41; ++y) {
        auto neighbors = get_neighbors(current);
        int next_row = -1;
        for (int neighbor : neighbors) {
            if (id_dist[neighbor] == dist + 1) {
                // going further away, so next row
                next_row = neighbor;
                break;
            }
        }
        if (next_row == -1) {
            assert(y == 40);
        }

        for (int x = 1; x < 41; ++x) {
            if (current == 1) {
                printf("One:   (%d, %d)\n", x, y);
            } else if (current == 2) {
                printf("Two:   (%d, %d)\n", x, y);
            } else if (current == 3) {
                printf("Three: (%d, %d)\n", x, y);
            } else if (current == 2026) {
                printf("2026:  (%d, %d)\n", x, y);
            }

            bool found = false;
            for (int neighbor : neighbors) {
                if (id_dist[neighbor] == dist - 1 && visited.count(neighbor) == 0) {
                    current = neighbor;
                    visited.insert(current);
                    dist = id_dist[current]; // set, but not used
                    neighbors = get_neighbors(current);
                    found = true;
                    break;
                }
            }
            assert(found);
        }

        current = next_row;
        visited.insert(current);
        dist = id_dist[current];
    }

    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.

#if 0
    // for part 2, find the 4 corners, this is easy they have the four worst steps
    // now given that, it makes our cube, but not necessarely the sides...?
    // we can find 'a side', we will name our corner with random names, the first one being TOP-LEFT, the second one TOP-RIGHT
    // BOTTOM-RIGHT and BOTTOM-LEFT. Now we have done all 4 sides.
    // We can find then the inner ones as well and we can associate these sides as well so that inner coners are also oriented the same way
    // We keep doing that until:
    // We find ID 1, 2 and 3, that tells us the orientation of the grid
    // ID: 2026. That tells us which coordinate to find
    // then we return the actual coordinate
    
    Corners corners;
    Sides sides;
    set_corners_and_sides(corners, sides);
    all_grid_corners.push_back(corners);
    all_grid_sides.push_back(sides);

    // we have all walls, and they are going in clockwise order
    // now check if we have found ID 1, 2, 3 or 2026 and note them
    // we will note them by their wall index, and how deep they were found
    maybe_set_coordinates(0, sides);

    // now, keep going diagonal and associate walls properly (e.g. inner top-wall matches outer top-wall)
    // keep doing that until we have all coordinates
    // then we can figure out the real position of the item

    // Recurse inside, same idea
    int depth = 1;
    while (!has_all_coordinates()) {
        Corners innerCorners;

        auto neighbors = common_neighbors(sides.top[1], sides.left[sides.left.size() - 2]);
        printf("Neighbors of top[1] and left[-2]: ");
        for (int n : neighbors) {
            printf("%d ", n);
        }
        printf("\n");
        
        assert(neighbors.size() == 2);
        neighbors.erase(corners.topLeft);
        assert(neighbors.size() == 1);
        innerCorners.topLeft = *neighbors.begin();

        neighbors = common_neighbors(sides.top[sides.top.size() - 2], sides.right[1]);
        printf("Neighbors of top[-2] and right[1]: ");
        for (int n : neighbors) {
            printf("%d ", n);
        }
        printf("\n");
        assert(neighbors.size() == 2);
        neighbors.erase(corners.topRight);
        assert(neighbors.size() == 1);
        innerCorners.topRight = *neighbors.begin();

        neighbors = common_neighbors(sides.right[sides.right.size() - 2], sides.bottom[1]);
        printf("Neighbors of right[-2] and bottom[1]: ");
        for (int n : neighbors) {
            printf("%d ", n);
        }
        printf("\n");
        assert(neighbors.size() == 2);
        neighbors.erase(corners.bottomRight);
        assert(neighbors.size() == 1);
        innerCorners.bottomRight = *neighbors.begin();

        neighbors = common_neighbors(sides.bottom[sides.bottom.size() - 2], sides.left[1]);
        printf("Neighbors of bottom[-2] and left[1]: ");
        for (int n : neighbors) {
            printf("%d ", n);
        }
        printf("\n");
        assert(neighbors.size() == 2);
        neighbors.erase(corners.bottomLeft);
        assert(neighbors.size() == 1);
        innerCorners.bottomLeft = *neighbors.begin();

        erase_sides(sides);
        set_corners_and_sides(innerCorners, sides);
        all_grid_corners.push_back(innerCorners);
        corners = innerCorners; // set for next pass
        all_grid_sides.push_back(sides);

        maybe_set_coordinates(depth, sides);
        depth++;
    }

    // welp! we have all coordinates now (or we failed greatly) and we know how to move around it
    struct GridCoordinate {
        int wallIndex = -1; // 0 = top, 1 = right, 2 = bottom, 3 = left
        int depth = -1; // 0 = outer, 1 = one more ... n = middle
        int pos = -1; // 0 = corner, 1 = next element on the wall, ... n = other corner
    };

    print_coordinates("1", one);        // global 47,30
    print_coordinates("2", two);        // global 10,22
    print_coordinates("3", three);      // global 12,20
    print_coordinates("2026", secret);  // global TO FIND
#endif
}