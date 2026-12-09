#pragma once

#include <vector>
#include <set>
#include <iostream>
#include <map>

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

std::vector<std::string> split(std::string s, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}

template <typename T>
void print_set(set<T> s) {
    std::cout << "{";
    for(auto it = s.begin(); it != s.end(); it++) {
        std::cout << *it << ", ";
    }
    std::cout << "}" << std::endl;
}

template <typename T, typename U>
void print_map(map<T, U> &m) {
    for(auto it = m.begin(); it != m.end(); it++) {
        std::cout << "Key: " << it->first << " Value: " << it->second << std::endl;
    }
    std::cout << std::endl;
}

template <typename T>
void print_map(map<T, pair<int, int>> &m) {
    for(auto it = m.begin(); it != m.end(); it++) {
        std::cout << "Key: " << it->first << " Value: " << "(" << it->second.first << ", " << it->second.second << ")" << std::endl;
    }
    std::cout << std::endl;
}
