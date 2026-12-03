#pragma once

#include <vector>

using namespace std;

template <typename T>
void print_2d_vector(vector<vector<T>> &v) {
    std::cout << "[" << std::endl;
    for(auto it = v.begin(); it != v.end(); it++) {
        vector<T> row = *it;
        std::cout << "[";
        for(int j = 0; j < row.size(); j++) {
            std::cout << row[j] << ", ";
        }
        std::cout << "]" << std::endl;
    }
    std::cout << "]" << std::endl;
}

template <typename T>
void print_1d_vector(vector<T> &v) {
    std::cout << "[";
    for(auto it = v.begin(); it != v.end(); it++) {
        std::cout << *it << ", ";
    }
    std::cout << "]" << std::endl;
}

template <typename T, typename U>
void print_pair(pair<T, U> &p) {
    std::cout << "(" << p.first << ", " << p.second << ")" << std::endl;
}
