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

struct Info {
    std::string id;

    // if we know the position
    bool position=false;
    int pos_x, pos_y;

    // if it depends on an offset
    bool offset=false;
    int offset_x, offset_y;
    std::string offset_target;

    // if it is between two values
    bool between=false;
    std::string between_a, between_b;

    // if it is the opposite of between two values
    bool side=false;
    std::string middle, other_side;
};

struct Position {
    int x, y;
    bool solved = false;
};

std::map<std::string, std::vector<Info>> infos_map;

Position get_resolved_position(const std::string& id) // only valid to call if the position has been resolved
{
    for (auto& info : infos_map[id]) {
        if (info.position) {
            return Position{info.pos_x, info.pos_y};
        }
    }
    assert(false);
    return Position{-1, -1};
}

Position resolve(const std::string &id, std::set<std::string>& crumbs) {
    auto& infos = infos_map[id];
    Position pos;
    for (auto& info : infos) {
        if (info.position) {
            pos.x = info.pos_x;
            pos.y = info.pos_y;
            pos.solved = true;
            break;
        } else if (info.offset) {
            if (crumbs.count(info.offset_target) != 0) { // avoid circular
                continue;
            }

            for (int i = 0; i < crumbs.size(); ++i) printf(" ");
            printf("%s: %s\n", id.c_str(), info.offset_target.c_str());
            crumbs.insert(info.offset_target);
            Position maybeSolved = resolve(info.offset_target, crumbs);
            if (!maybeSolved.solved) {
                crumbs.erase(info.offset_target);
                continue;
            }

            info.position = true;
            info.offset = false;

            auto resolved_position = get_resolved_position(info.offset_target);
            info.pos_x = resolved_position.x + info.offset_x;
            info.pos_y = resolved_position.y + info.offset_y;
            pos.x = info.pos_x;
            pos.y = info.pos_y;
            pos.solved = true;
            printf("%s solved to (%d, %d)\n", id.c_str(), pos.x, pos.y);
            crumbs.erase(info.offset_target);
            break;
        } else if (info.between) {
            if (crumbs.count(info.between_a) != 0 || crumbs.count(info.between_b)) {
                continue;
            }

            // omg, there is folding stuff we can do
            // if A is between X and Y
            // and A is also between X and Z
            // then Y == Z
            for (int i = 0; i < crumbs.size(); ++i) printf(" ");
            printf("%s: %s, %s\n", id.c_str(), info.between_a.c_str(), info.between_b.c_str());

            crumbs.insert(info.between_a);
            Position maybeSolvedA = resolve(info.between_a, crumbs);
            if (!maybeSolvedA.solved) {
                crumbs.erase(info.between_a);
                continue;
            }

            crumbs.insert(info.between_b);
            Position maybeSolvedB = resolve(info.between_b, crumbs);
            if (!maybeSolvedB.solved) {
                crumbs.erase(info.between_a);
                crumbs.erase(info.between_b);
                continue;
            }
            info.position = true;
            info.between = false;

            auto resolved_A = get_resolved_position(info.between_a);
            auto resolved_B = get_resolved_position(info.between_b);
            info.pos_x = (resolved_A.x + resolved_B.x)/2;
            info.pos_y = (resolved_A.y + resolved_B.y)/2;
            pos.x = info.pos_x;
            pos.y = info.pos_y;
            pos.solved = true;
            printf("%s solved to (%d, %d)\n", id.c_str(), pos.x, pos.y);
            crumbs.erase(info.between_a);
            crumbs.erase(info.between_b);
            break;
        } else if (info.side) {
            if (crumbs.count(info.middle) != 0 || crumbs.count(info.other_side)) {
                continue;
            }

            for (int i = 0; i < crumbs.size(); ++i) printf(" ");
            printf("%s: %s, %s\n", id.c_str(), info.middle.c_str(), info.other_side.c_str());

            crumbs.insert(info.middle);
            Position maybeSolvedMiddle = resolve(info.middle, crumbs);
            if (!maybeSolvedMiddle.solved) {
                crumbs.erase(info.middle);
                continue;
            }
            
            crumbs.insert(info.other_side);
            Position maybeSolvedOtherSide = resolve(info.other_side, crumbs);
            if (!maybeSolvedOtherSide.solved) {
                crumbs.erase(info.middle);
                crumbs.erase(info.other_side);
                continue;
            }

            info.position = true;
            info.side = false;
            auto resolved_middle = get_resolved_position(info.middle);
            auto resolved_other_side = get_resolved_position(info.other_side);
            info.pos_x = 2 * resolved_middle.x - resolved_other_side.x;
            info.pos_y = 2 * resolved_middle.y - resolved_other_side.y;

            pos.x = info.pos_x;
            pos.y = info.pos_y;
            pos.solved = true;
            printf("%s solved to (%d, %d)\n", id.c_str(), pos.x, pos.y);
            crumbs.erase(info.middle);
            crumbs.erase(info.other_side);
            break;
        }
    }

    return pos;
}

void replace(const std::string& from, const std::string &to) {
    for (auto& infos : infos_map) {
        for (auto& info : infos.second) {
            if (info.between_a == from) info.between_a = to;
            if (info.between_b == from) info.between_b = to;
            if (info.id == from) info.id = to;
            if (info.middle == from) info.middle = to;
            if (info.offset_target == from) info.offset_target = to;
            if (info.other_side == from) info.other_side = to;
        }
    }

    auto it = infos_map.find(from);
    if (it != infos_map.end()) {
        for (auto& elem : (*it).second) {
            infos_map[to].push_back(elem);
        }
        infos_map.erase(from);
    }
}

void fold() {
again:
    for (auto& infos : infos_map) {
        if (infos.second.size() >= 1) {
            // only care about between because they are relative
            std::string previousIdA, previousIdB;
            for (auto& between : infos.second) {
                if (between.between) {
                    if (between.between_a == previousIdA) {
                        if (between.between_b != previousIdB) {
                            printf("Fold %s to %s\n", between.between_b.c_str(), previousIdB.c_str());
                            replace(between.between_b, previousIdB);
                            goto again;
                        }
                    } else if (between.between_b == previousIdB) {
                        if (between.between_a != previousIdA) {
                            printf("Fold %s to %s\n", between.between_a.c_str(), previousIdA.c_str());
                            replace(between.between_a, previousIdA);
                            goto again;
                        }
                    } else {
                        previousIdA = between.between_a;
                        previousIdB = between.between_b;
                    }
                }
            }
        }
    }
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
            infos_map[info.id].push_back(info);
        } else if (rest_of_line.find("is between") != std::string::npos) {
            info.between = true;
            char between_a[256], between_b[256];
            sscanf(rest_of_line.c_str(), " is between %s and %s", between_a, between_b);
            info.between_a = between_a;
            info.between_b = between_b;
            infos_map[info.id].push_back(info);
            
            // also insert rules for the two sides case
            info.between = false;
            info.side = true;
            info.middle = id;
            info.id = between_a;
            info.other_side = between_b;
            infos_map[info.id].push_back(info);

            info.id = between_b;
            info.other_side = between_a;
            infos_map[info.id].push_back(info);
        } else if (rest_of_line.find("is ") != std::string::npos || rest_of_line.find("is ") != std::string::npos) {
            info.offset = true;
            char from_id[256];
            sscanf(rest_of_line.c_str(), " is %d,%d from %s", &info.offset_x, &info.offset_y, from_id);
            info.offset_target = from_id;
            infos_map[info.id].push_back(info);

            // also insert rules for the opposite case
            info.offset_x = -info.offset_x;
            info.offset_y = -info.offset_y;
            auto oldtarget = info.offset_target;
            info.offset_target = info.id;
            infos_map[oldtarget].push_back(info);
        }
    }

    fold();

    std::set<std::string> crumbs;
    //Position pos = resolve("SHOVEL", crumbs);
    //printf("Position: %d,%d\n", pos.x, pos.y);

    crumbs.clear();
    crumbs.insert("X");
    Position pos = resolve("X", crumbs);
    printf("Position: %d,%d\n", pos.x, pos.y);
}