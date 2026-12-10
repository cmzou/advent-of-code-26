#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include "util.h"

using namespace std;

class Travel {
    public:
        vector<string> to {};
        string method {}; // values: BTWN, FROM
        pair<int,int> from_val {}; // only set if method=FROM
};

class Node {
    public:
        vector<Travel> travels {};
        pair<int, int> coord {};
        bool is_coord_defined { false };

        int get_degree() {
            set<string> next_nodes;
            for(auto t : travels) {
                for(auto s : t.to) {
                    next_nodes.insert(s);
                }
            }

            return next_nodes.size();
        }
};

pair<int, int> calc_between(pair<int, int> p1, pair<int, int> p2) {
    int btwn1 = (p1.first + p2.first) / 2;
    int btwn2 = (p1.second + p2.second) / 2;

    return make_pair(btwn1, btwn2);
}

// If your coord is known, and one of your between coords is known,
// you can calculate the third coordinate
void calc_between(string location, unordered_map<string, Node> &node_map) {
    auto n = node_map[location];
    auto n_coord = n.coord;

    for(auto t : n.travels) {
        if(t.method == "BTWN") {
            auto btwn1 = t.to[0];
            auto btwn2 = t.to[1];

            pair<int, int> known_coord;
            string unknown_n;
            if(node_map[btwn1].is_coord_defined && node_map[btwn2].is_coord_defined) {
                continue;
            }
            if(node_map[btwn1].is_coord_defined) {
                known_coord = node_map[btwn1].coord;
                unknown_n = btwn2;
            } else if(node_map[btwn2].is_coord_defined) {
                known_coord = node_map[btwn2].coord;
                unknown_n = btwn1;
            } else {
                continue;
            }

            node_map[unknown_n].coord = make_pair(n_coord.first*2 - known_coord.first, n_coord.second*2 - known_coord.second);
            node_map[unknown_n].is_coord_defined = true;
        }
    }
}

pair<int, int> get_coord(string location, unordered_map<string, Node> &node_map) {
    // cout << "get_cord location: " << location << endl;
    auto n = node_map[location];

    if(n.is_coord_defined) {
        // cout << "coord defined" << endl;
        // calc_between(location, node_map);
        return n.coord;
    }
    if(n.travels.size() == 0) {
        // cout << "Node: " << location << " is undefined";
        throw -1;
    }
    // Try each travel path until one resolves
    for(auto t : n.travels) {
        bool is_valid { true };
        if(t.method == "FROM") {
            // cout << "FROM traveling to: " << t.to[0] << endl;
            pair<int, int> t_coord;
            try {
                t_coord = get_coord(t.to[0], node_map);

            } catch (int x) {
                is_valid = false;
            }
            if(!is_valid) {
                continue;
            }
            node_map[location].coord = make_pair(t_coord.first + t.from_val.first, t_coord.second + t.from_val.second);
            node_map[location].is_coord_defined = true;
            return node_map[location].coord;
        }
        if(t.method == "BTWN") {
            // cout << "BTWN traveling to: " << t.to[0] << ", " << t.to[1] << endl;
            pair<int, int> t1_coord;
            pair<int, int> t2_coord;
            // A is between B and C
            // implies that B is 2Ax-Cx,2Ay-Cy away from A
            // (between formula solve for B)
            try {
                t1_coord = get_coord(t.to[0], node_map);
            } catch (int x) {
                is_valid = false;
            }
            try {
                t2_coord = get_coord(t.to[1], node_map);

            } catch (int x) {
                is_valid = false;
            }
            if(!is_valid) {
                continue;
            }
            node_map[location].coord = calc_between(t1_coord, t2_coord);
            node_map[location].is_coord_defined = true;
            return node_map[location].coord;
        }
    }
    return make_pair(0,0);
}

unordered_map<string, Node> node_map;

int main() {
    string input_fname = "./data/test3.txt";

    std::ifstream f(input_fname);
    string line;

    while(std::getline(f, line)) {
        auto line_parts = split(line, " ");
        string location = line_parts[0];

        if(node_map.find(location) != node_map.end()) {
            Node line_node = node_map[location];
        } else {
            Node line_node {};
            node_map[location] = line_node;
        }

        Node &line_node = node_map[location];

        if(line.find("is at") != std::string::npos) {
            string coord = line_parts[line_parts.size() - 1];
            int x_coord = stoi(split(coord, ",")[0]);
            int y_coord = stoi(split(coord, ",")[1]);

            line_node.coord = make_pair(x_coord, y_coord);
            line_node.is_coord_defined = true;
        } else if(line.find("from") != std::string::npos) {
            string dist = line_parts[2];
            string to = line_parts[line_parts.size() - 1];
            pair<int, int> from_val = make_pair(stoi(split(dist, ",")[0]), stoi(split(dist, ",")[1]));

            Travel t {vector<string> { to }, "FROM", from_val};
            line_node.travels.push_back(t);

            // FROM is bi-directional
            Travel t1 {vector<string> { location }, "FROM", make_pair(-1*from_val.first, -1*from_val.second)};
            if(node_map.find(to) != node_map.end()) {
                // Already traversed at some point
                node_map[to].travels.push_back(t1);
            } else {
                // First time seeing to node
                Node to_node {};
                node_map[to] = to_node;
                to_node.travels.push_back(t1);
            }
        } else { // BTWN
            string to1 = line_parts[line_parts.size() - 1];
            string to2 = line_parts[line_parts.size() - 3];

            // cout << "location: " << location << " traveling to "
            //      << to1 << ", " << to2 << endl;

            Travel t {vector<string> {to1, to2}, "BTWN"};
            line_node.travels.push_back(t);
        }

    }

    // // print Nodes
    // for(auto pair : node_map) {
    //     cout << pair.first
    //          << "\t -> "
    //          << "is_coord_defined: "
    //          << pair.second.is_coord_defined
    //          << " | coord: "
    //          << "("
    //          << pair.second.coord.first
    //          << ", "
    //          << pair.second.coord.second
    //          << ")"
    //          << endl;
    //     for(auto t : pair.second.travels) {
    //         cout
    //             << "\t | travel node to[0]: "
    //             << t.to[0]
    //             << " | travel node method: "
    //             << t.method
    //             << " | travel node from_val[0]: "
    //             << t.from_val.first
    //             << endl;

    //     }
    // }

    // cout << endl;

    auto b_coord = get_coord("b", node_map);
    cout << "b_coord: ";
    print_pair(b_coord);


    // auto shovel_coord = get_coord("SHOVEL", node_map);

    // cout << endl;

    // cout << "after get_coord: " << endl;
    // for(auto pair : node_map) {
    //     cout << pair.first
    //          << "\t -> "
    //          << "is_coord_defined: "
    //          << pair.second.is_coord_defined
    //          << " coord: "
    //          << "("
    //          << pair.second.coord.first
    //          << ", "
    //          << pair.second.coord.second
    //          << ")"
    //          << endl;
    // }

    // cout << "shovel_coord: ";
    // print_pair(shovel_coord);

    // auto WG_coord = get_coord("WG", node_map);
    // cout << "WG_coord: ";
    // print_pair(WG_coord);


    // auto SGKTGN_coord = get_coord("SGKTGN", node_map);
    // cout << "SGKTGN_coord: ";
    // print_pair(SGKTGN_coord);


    // auto mj_coord = get_coord("MJ", node_map);
    // cout << "mj_coord: ";
    // print_pair(mj_coord);


    // auto x_coord = get_coord("X", node_map);
    // cout << "x_coord: ";
    // print_pair(x_coord);


    return 0;
}
