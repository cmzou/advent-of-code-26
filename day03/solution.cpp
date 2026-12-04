#include <iostream>
#include <string>
#include <set>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>

#include "util.h"

using namespace std;

const char TREE = '#';
const char GROUND = '.';

vector<pair<int, int>> parse_forest(string &fname) {
    vector<pair<int, int>> forest;

    std::ifstream f(fname);

    string line;

    int i = 0;
    while(std::getline(f, line)) {
        for(int j = 0; j < line.size(); j++) {
            if(line[j] == TREE) {
                forest.push_back(make_pair(i, j));
            }
        }
        i++;
    }

    return forest;
}

int find_squares(vector<pair<int, int>> &forest, bool rotated=false) {
    int num_squares = 0;
    for(int i = 0; i < forest.size() - 1; i++) {
        pair<int, int> ltree = forest[i];

        // Iterate through trees
        for(int rtree_index = i + 1; rtree_index < forest.size(); rtree_index++) {
            pair<int, int> rtree = forest[rtree_index];

            bool cond;
            if(rotated) {
                cond = true;
            } else {
                cond = ltree.first == rtree.first; // only trees in the same row
            }
            if(cond) {
                int x_dist = rtree.first - ltree.first;
                int y_dist = rtree.second - ltree.second;

                auto btree = make_pair(ltree.first + y_dist, ltree.second - x_dist);
                auto brtree = make_pair(rtree.first + y_dist, rtree.second - x_dist);

                if(btree.first <= ltree.first) {
                    continue;
                }

                if(find(forest.begin(), forest.end(), btree) != forest.end()) {
                    if(find(forest.begin(), forest.end(), brtree) != forest.end()) {
                        num_squares += 1;
                        // std::cout << "Square coords: " << std::endl;
                        // print_pair(ltree);
                        // print_pair(rtree);
                        // print_pair(btree);
                        // print_pair(brtree);
                    }
                }
            } else {
                break;
            }
        }
    }

    return num_squares;
}

int main() {
    string input_fname = "./data/final.txt";

    auto forest = parse_forest(input_fname);
    int num_squares = find_squares(forest, true);

    std::cout << "Squares: " << num_squares << std::endl;
    
    return 0;
}
