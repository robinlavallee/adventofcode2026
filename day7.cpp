#include <algorithm>

#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <queue>
#include <string>
#include <set>
#include <vector>

/*
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
*/

std::map<std::string, std::set<std::string>> dependencies; // A depends on B
std::map<std::string, std::set<std::string>> reverse_dependencies; // B is needed to resolve A

struct Info {
    std::string id;
    bool position=false;
    int pos_x, pos_y;

    bool offset=false;
    int offset_x, offset_y;
    std::string offset_target;

    bool between=false;
    std::string between_a, between_b;
};

struct Position {
    int x, y;
};

std::map<std::string, Info> infos;

Position resolve(const std::string &id) {
    auto& info = infos[id];
    if (info.position) {
        // nothing
    } else if (info.offset) {
        resolve(info.offset_target);
        info.position = true;
        info.offset = false;
        info.pos_x = infos[info.offset_target].pos_x + info.offset_x;
        info.pos_y = infos[info.offset_target].pos_y + info.offset_y;
    } else if (info.between) {
        resolve(info.between_a);
        resolve(info.between_b);
        info.position = true;
        info.between = false;
        info.pos_x = (infos[info.between_a].pos_x + infos[info.between_b].pos_x)/2;
        info.pos_y = (infos[info.between_a].pos_y + infos[info.between_b].pos_y)/2;
    }

    return Position{info.pos_x, info.pos_y};
}

void day7() {
    std::ifstream file("day7_input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string id;
        iss >> id;
        std::string rest_of_line;
        std::getline(iss, rest_of_line);
        
        Info info;
        info.id = id;
        if (rest_of_line.find("is at") != std::string::npos) {
            info.position = true;
            sscanf(rest_of_line.c_str(), " is at %d,%d", &info.pos_x, &info.pos_y);
        } else if (rest_of_line.find("is between") != std::string::npos) {
            info.between = true;
            char between_a[256], between_B[256];
            sscanf(rest_of_line.c_str(), " is between %s and %s", between_a, between_B);
            info.between_a = between_a;
            info.between_b = between_B;
            dependencies[info.id].insert(info.between_a);
            dependencies[info.id].insert(info.between_b);
            reverse_dependencies[info.between_a].insert(info.id);
            reverse_dependencies[info.between_b].insert(info.id);           
        } else if (rest_of_line.find("is ") != std::string::npos || rest_of_line.find("is ") != std::string::npos) {
            info.offset = true;
            char from_id[256];
            sscanf(rest_of_line.c_str(), " is %d,%d from %s", &info.offset_x, &info.offset_y, from_id);
            info.offset_target = from_id;
            dependencies[info.id].insert(from_id);
            reverse_dependencies[from_id].insert(info.id);
        }
        infos[info.id] = info;
    }

    Position pos = resolve("SHOVEL");
    printf("Position: %d,%d", pos.x, pos.y);
}