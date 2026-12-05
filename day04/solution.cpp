#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <vector>
#include "util.h"

using namespace std;

int count_distinct_char(string &s) {
    set<char> seen_char { };
    for(char c : s) {
        if((seen_char.find(c) == seen_char.end()) && (c != '?')) {
            seen_char.insert(c);
        }
    }

    return seen_char.size();
}

void rpad(string &line, int len) {
    for(int curr_len = line.size(); curr_len < len; curr_len++) {
        line += '?';
    }
}

vector<string> divide_instructions(string &line, int divide_len) {
    vector<string> divided_instructions; // a little duplication
    for(int i = 0; i < line.size(); i = i + divide_len) {
        string line_substr = line.substr(i, divide_len);
        rpad(line_substr, divide_len);
        divided_instructions.push_back(line_substr);
    }

    return divided_instructions;
}

bool is_subset(string &s1, string &s2) {
    for(int i = 0; i < s1.size(); i++) {
        if(!((s1[i] == s2[i]) || (s1[i] == '?') || (s2[i] == '?'))) {
            return false;
        }
    }
    return true;
}

int calc_min_instructions(string &line, string &waypoints) {
    int min_instructions;

    int n_distinct_colors = count_distinct_char(line);

    if((n_distinct_colors == 0) || (n_distinct_colors == 1)) {
        return 1;
    }

    min_instructions = n_distinct_colors;
    while(min_instructions < line.size()) {
        vector<string> divided_instructions = divide_instructions(line, min_instructions);
        // std::cout << "divided_instructions: ";
        // print_1d_vector(divided_instructions);

        bool cont = false;
        for(int i = 0; i < divided_instructions.size() - 1; i++) {
            for(int j = 0; j < divided_instructions.size(); j++) {
                if(!is_subset(divided_instructions[i], divided_instructions[j])) {
                    // std::cout << "Not a subset: " << divided_instructions[i] << " & " << divided_instructions[i+1] << std::endl;
                    min_instructions += 1;
                    cont = true;
                    break;
                }
            }
            if(cont) {
                break;
            }
        }
        if(!cont) {
            break;
        }
    }

    return min_instructions;
}

int main() {
    string input_fname = "./data/final.txt";
    string waypoints = "roygbv";

    std::ifstream f(input_fname);

    string full_line = "";
    string line;

    int total_instructions = 0;
    while(std::getline(f, line)) {
        // int min_instructions = calc_min_instructions(line, waypoints);
        // total_instructions += min_instructions;
        full_line += line;
        // std::cout << "Line: " << line << std::endl;
        // std::cout << "Min instructions: " << min_instructions << std::endl;
        // std::cout << std::endl;
    }

    total_instructions = calc_min_instructions(full_line, waypoints);

    std::cout << "Total instructions: " << total_instructions << std::endl;

    return 0;
}
