#include <fstream>
#include <string>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>
#include <set>

#include "util.h"

using namespace std;

void append(string &display, int input) {
    string str_input = to_string(input);
    if(display == "0") {
        display = str_input;
    } else {
        display += str_input;
    }
}

void multi(string &display, int input) {
    int int_display = stoi(display);

    display = to_string(int_display * input);
}

void divide(string &display, int input) {
    int int_display = stoi(display);

    display = to_string((int)floor(int_display / input));
}


void push_replace(string &display, int &from, int &replacement) {
    string replace_word = to_string(from);
    string replace_by = to_string(replacement);
    // Find the first occurrence of the substring
    size_t pos = display.find(replace_word);

    // Iterate through the string and replace all
    // occurrences
    while (pos != string::npos) {
        // Replace the substring with the specified string
        display.replace(pos, replace_word.size(), replace_by);

        // Find the next occurrence of the substring
        pos = display.find(replace_word,
                            pos + replace_by.size());
    }

}

void octal(string &display) {
    stringstream buffer;
    buffer << std::oct << stoi(display);
    display = buffer.str();
}

void bksp(string &display) {
    if(display.size() == 1) {
        display = "0";
    } else {
        display.erase(display.size() - 1, 1);
    }
}

vector<int> parse_numbers(string &n) {
    vector<int> numbers;
    int start_i = -1;
    for(int i = 0; i < n.size(); i++) {
        if((std::isdigit(n[i])) && (start_i == -1)) {
            start_i = i;
        }
        if((!std::isdigit(n[i])) && (start_i != -1)) {
            numbers.push_back(stoi(n.substr(start_i, i)));
            start_i = -1;
        }
    }

    return numbers;
}

int run_button_combos(vector<string> &buttons, int combo_size) {
    vector<vector<string>> button_combos {};
    int button_sum = 0;
    set<int> button_sums = { 0 };

    // Observation 1: if there is no "append" button, the answer always = 0
    vector<string> append_buttons;
    for(string s : buttons) {
        if( 
            (s[1] != '*') && (s[1] != '/') && 
            (s.find("->") == string::npos) && (s.find("oct") == string::npos) && (s.find("bksp") == string::npos)
        ) {
            append_buttons.push_back(s);
        }
    }

    if(append_buttons.size() == 0) {
        return button_sum;
    }

    // Observation 2: Each combo must begin with an append
    for(string append_button : append_buttons) {
        string display = "0";
        int append_button_num = parse_numbers(append_button)[0];
        append(display, append_button_num);

        int i = 0;
        while(i < combo_size) {
            for(int j = 0; j < buttons.size(); j++) {
                string button = buttons[j];
                if(button.find("->") != string::npos) {
                    vector<int> from_replace = parse_numbers(button);
                    push_replace(display, from_replace[0], from_replace[1]);
                } else if(button[1] == '*') {
                    multi(display, parse_numbers(button)[0]);
                } else if(button[1] == '/') {
                    divide(display, parse_numbers(button)[0]);
                } else if(button[1] == 'o') {
                    octal(display);
                } else if(button[1] == 'b') {
                    bksp(display);
                }
                else {
                    append(display, parse_numbers(button)[0]);
                }

                i++;
            }

        }
        
        
    }

    return button_sum;
}


int sum_set(set<int> &int_set) {
    int tot = 0;
    for(int e : int_set) {
        tot += e;
    }
    return tot;
}

// run_button_combos_recursive("0", buttons, 3, {})
set<int> run_button_combos_recursive(string display, vector<string> buttons, int combo_size, set<int> &button_sums) {
    print_set(button_sums);
    if(combo_size == 0) {
        // return stoi(display);
        return button_sums;
    }
    
    int running_sum = 0;
    for(int i = 0; i < buttons.size(); i++) {
        string modif_display = display;
        string button = buttons[i];
        if(button.find("->") != string::npos) {
            vector<int> from_replace = parse_numbers(button);
            push_replace(modif_display, from_replace[0], from_replace[1]);
        } else if(button[1] == '*') {
            multi(modif_display, parse_numbers(button)[0]);
        } else if(button[1] == '/') {
            divide(modif_display, parse_numbers(button)[0]);
        } else if(button[1] == 'o') {
            octal(modif_display);
        } else if(button[1] == 'b') {
            bksp(modif_display);
        }
        else {
            append(modif_display, parse_numbers(button)[0]);
        }

        int int_display = stoi(modif_display);
        std::cout << "printed";

        // int multiplier = 0;
        if(button_sums.find(int_display) == button_sums.end()) {
            std::cout << "inserted";
            button_sums.insert(int_display);
            // multiplier = 1;
        }
        run_button_combos_recursive(modif_display, buttons, combo_size - 1, button_sums);
    }
    return button_sums;
}


int main() {
    string input_fname = "./data/final.txt";

    std::ifstream f(input_fname);
    string line;

    string display = "0";

    vector<string> buttons;

    while(std::getline(f, line)) {
        buttons = split(line, " ");
    }

    // Part one
    set<int> button_sums;

    run_button_combos_recursive(display, buttons, 3, button_sums);

    int tot = sum_set(button_sums);

    std::cout << "Tot: " << tot << std::endl;

    return 0;
}
