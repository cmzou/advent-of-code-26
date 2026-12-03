#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

void construct_waypoints_dists(vector<vector<int>> &waypoints_dists, int waypoints_len) {
    // 2D distance vector between every possible waypoint
    int start_value = waypoints_len;
    for(int i = 0; i < waypoints_len; i++) {
        for(int j = 0; j < waypoints_len; j++) {
            waypoints_dists[j][i] = ((start_value - j) + i) % waypoints_len;
            if(waypoints_dists[j][i] == 0) {
                waypoints_dists[j][i] = waypoints_len;
            }
        }
    }
}

int instruction_to_int(char& p, string &waypoints) {
    return waypoints.find(p);
}

int calc_travel_distance(string& program, vector<vector<int>> &waypoints_dists, string &waypoints) {
    int distance = 0;
    int start_i = 0;
    for(int i = 0; i < program.size(); i++) {
        int end_i = instruction_to_int(program[i], waypoints);

        int travel_distance = waypoints_dists[start_i][end_i];
        distance = distance + travel_distance;

        start_i = (start_i + travel_distance) % waypoints_dists.size();

    }

    return distance;
}

map<int, int> count_occurrences(string &program, string &waypoints) {
    // Get the occurence of each waypoint in the program
    map<int, int> program_waypoints_ct;

    for(int i = 0; i < program.size(); i++) {
        int program_i_int = instruction_to_int(program[i], waypoints);
        if(program_waypoints_ct.find(program_i_int) != program_waypoints_ct.end()) {
            program_waypoints_ct[program_i_int] += 1;
        } else {
            program_waypoints_ct[program_i_int] = 1;
        }
    }

    return program_waypoints_ct;
}

void print_map(map<int, int> &m) {
    for(auto it = m.begin(); it != m.end(); it++) {
        std::cout << "Key: " << it->first << " Value: " << it->second << std::endl;
    }
    std::cout << std::endl;
}

int find_index_of_max(vector<int> v) {
    int max_e = 0;
    int max_i = -1;
    for(int i = 0; i < v.size(); i++) {
        if(v[i] > max_e) {
            max_e = v[i];
            max_i = i;
        }
    }

    return max_i;
}

int get_longest_program_distance(string &program, string &waypoints, vector<vector<int>> &waypoints_dists) {
    int longest_program_distance = 0;

    map<int, int> program_waypoints_ct = count_occurrences(program, waypoints);

    // For each current instruction, try to find the largest possible move
    int current_pos = 0;
    while(true) {
        if(program_waypoints_ct.size() <= 0) {
            break;
        }

        int largest_possible_pos = 0;
        int largest_possible_dist = 0;
        for(auto it = program_waypoints_ct.begin(); it != program_waypoints_ct.end(); it++) {
            int next_possible_dist = waypoints_dists[current_pos][it->first];
            if(next_possible_dist > largest_possible_dist) {
                largest_possible_dist = next_possible_dist;
                largest_possible_pos = it->first;
            }
        }

        // std::cout << "Starting pos: " << current_pos << std::endl;
        // std::cout << "Moving to pos: " << largest_possible_pos << " with dist: " << largest_possible_dist << std::endl;
        
        longest_program_distance = longest_program_distance + largest_possible_dist;
        current_pos = largest_possible_pos;
        program_waypoints_ct[largest_possible_pos] = program_waypoints_ct[largest_possible_pos] - 1;
        if(program_waypoints_ct[largest_possible_pos] <= 0) {
            program_waypoints_ct.erase(largest_possible_pos);
        }
    }

    return longest_program_distance;
}

int main() {
    string waypoints = "roygbv";

    int waypoints_len = waypoints.size();
    vector<vector<int>> waypoints_dists(waypoints_len, vector<int>(waypoints_len));
    construct_waypoints_dists(waypoints_dists, waypoints_len);

    // vector<string> programs = { "roygbv", "vbgyor", "vvvvvv" };
    // vector<string> programs = { "rybryb", "vrvbvg", "groovyyoyo", "roygbvroygbvroygbv" };
    vector<string> programs = { "orbvbrvbovbrbvrbbvgbrroogroogbvrgrvgvbvobboovbobbogbgrrvrgrvbogvgbgvbobvrobrvggbrvvbovbvbvvrvovvgrvrgrgoovvgrogbvogvgbbvovgggrvgvgggogovvgoorvgovvvvgrvbgggorbgogbovovvggvgorvvvorbrbrrbbgogggboroggrrgbvrrrbovvrvggvbovgrrrvvovgoovvobovggrrvbvobbvrvggvbovbvgogbrrorogrbrvvgrvgoborbbroogogovvovvoogovbrrovvbobrvgvooovgvvobrovgvgvvbvgvbrbvvbrorvogbbrrgbbbgrbbgvggobrvbbboggororvvgbobvvoogbrgrogrrrvorvgborvbobvvrbbbrgbbrbvbvgbvvvggorvgrvrbgorogrvvrbvvogbobggvgvgrvggoogggvgvvrvbgvvgbvovvrbbrvggbbvvgbgbgoorgobbvbobrorvobvovvvrrgovrgvvbgggrrrggbgrgrrggvorvgvovobrgbvgrgggbvvogbgoovbgbgrbgvgrvbvrvvovvrvoborovvrrbvvgobbrborvogrvbbrgbrbrbrbbbgbbovvrbvgvvobgboogrrgvogrvoorvobgroovrrgrobvvgovbvovggrovovgvvbggrvrrgvgbbrvrbvrogbrgbvoovvbovovbrvrrororvvbbvrvbgvvgobbgvovvbvbogvvrrrvbbvvgvbrgborgrvrboovvgbvbrvbrvorrrorrrvvobovbobobrbbbgbgvgggbrgvrrvggrogvbgvbrrvbrbobrrvrgogooggovovvrrrobvgrgooggvgogrrooovgrovgvrbgvogovgvogorobogvgrrogbgvgovbvbbvbgbbvvgoovvvgrgvgbvoborrorvbbvbvgbvvogboogogvobgggroogro" };

    // Calculate travel distance
    for(string program : programs) {
        // int total_distance = calc_travel_distance(program, waypoints_dists, waypoints);
        int total_distance = get_longest_program_distance(program, waypoints, waypoints_dists);

        std::cout << "Program: " << program << " " << "Traveled: " << total_distance << std::endl;
    }

    return 0;
}
