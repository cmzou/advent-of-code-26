#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>
#include <cmath>

#include "util.h"

using namespace std;

// Only return the positive case
unsigned long long int calc_quad_root(unsigned long long int a, unsigned long long int b, unsigned long long int c) {
    unsigned long long int sqrt_sum = sqrt(b*b - 4*a*c);
    unsigned long long int s1 = ((-1)*b + sqrt_sum) / (2*a);
    return s1;
}

// password[N-j] = password[2(iteration - 1) - j]
unsigned long long int calc_prev_index(unsigned long long int iter_num, unsigned long long int j_until_iter_start) {
    return 2*(iter_num - 1) - j_until_iter_start;
}

// Return which iteration the given index is from
unsigned long long int calc_iteration_num(unsigned long long int index, unsigned long long int offset) {
    return floor(calc_quad_root(1, 1, (offset-index)*2)) + 1;
}

unsigned long long int calc_iter_offset(unsigned long long int index, unsigned long long int iter_num, unsigned long long int offset) {
    unsigned long long int i_start_iter = (iter_num*(iter_num+1)) / 2 + offset - iter_num; // = 1 + 2 + 3 + ... iter_num
    cout << "i_start_iter: " << i_start_iter << endl;
    return index - i_start_iter;
}

string build_password(string seed, unsigned long long int min_len) {
    vector<char> password;

    for(int i = 0; i < seed.size(); i++) {
        password.push_back(seed[i]);
    }

    int i = 0;
    while(password.size() < min_len) {
        // cout << "iter: " << i << endl;
        int i_len = i * 2;
        for(int j = i_len; j >= i; j--) {
            // cout << "pushing: " << password[j] << endl;
            password.push_back(password[j]);
        }
        i++;
    }

    string s(password.begin(), password.end());

    return s;
}

int main() {
    string input_fname = "./data/final.txt";

    std::ifstream f(input_fname);
    string line;

    string seed;
    int start; 
    int length;

    while(std::getline(f, line)) {
        auto split_line = split(line, ": ");
        if(line.find("Seed") != std::string::npos) {
            seed = split_line[1];
        } else if(line.find("start") != std::string::npos) {
            start = stoi(split_line[1]);
        } else {
            length = stoi(split_line[1]);
        }
    }

    cout << "seed: " << seed << endl;

    string password = build_password(seed, start+length);

    cout << "full password: " << password << endl;

    cout << "password: ";
    for(int i = start-1; i < start + length-1; i++) {
        cout << password[i];
    }
    cout << endl;


    // Part two

    vector<char> new_password;
    for(int i = 0; i < length; i++) {
        unsigned long long int start_index = start + i - 1 + 100000000000000;

        while(start_index > (start-1)) {
            std::cout << "curr start_index:\t " << start_index << endl;
            unsigned long long int iter_num = calc_iteration_num(start_index, seed.size());
            unsigned long long int j = calc_iter_offset(start_index, iter_num, seed.size());

            start_index = calc_prev_index(iter_num, j);

            std::cout << "new start_index:\t " << start_index << endl;
            std::cout << "iter_num:\t " << iter_num << endl;
            std::cout << "j:\t\t " << j << endl;
        }

        new_password.push_back(password[start_index]);
    }

    // cout << "part two password: ";
    // print_1d_vector(new_password);

    vector<char> v = new_password;

    std::cout << "[";
    for(auto it = v.begin(); it != v.end(); it++) {
        std::cout << *it;
    }
    std::cout << "]" << std::endl;



    return 0;
}
