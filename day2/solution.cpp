#include <iostream>
#include <string>
#include <vector>

using namespace std;

void construct_waypoints_map(vector<vector<int>> &waypoints_map, int waypoints_len) {
    int start_value = waypoints_len;
    for(int i = 0; i < waypoints_len; i++) {
        for(int j = 0; j < waypoints_len; j++) {
            waypoints_map[i][j] = ((start_value - j) + i) % waypoints_len;
            if(waypoints_map[i][j] == 0) {
                waypoints_map[i][j] = waypoints_len;
            }
        }
    }
}

int instruction_to_int(char& p, string &waypoints) {
    return waypoints.find(p);
}

int calc_travel_distance(string& program, vector<vector<int>> &waypoints_map, string &waypoints) {
    int distance = 0;
    int start_i = 0;
    for(int i = 0; i < program.size(); i++) {
        int program_i_int = instruction_to_int(program[i], waypoints);

        // std::cout << "current char: " << waypoints[start_i] << " " << start_i << std::endl;
        // std::cout << "next char: " << program[i] << " " << program_i_int << std::endl;

        int travel_distance = waypoints_map[program_i_int][start_i];
        distance = distance + travel_distance;

        // std::cout << "travel distance: " << travel_distance << std::endl;

        start_i = (start_i + travel_distance) % waypoints_map.size();

        // std::cout << std::endl;
    }

    return distance;
}


int main() {
    string waypoints = "roygbv";

    int waypoints_len = waypoints.size();
    vector<vector<int>> waypoints_map(waypoints_len, vector<int>(waypoints_len));
    construct_waypoints_map(waypoints_map, waypoints_len);

    // for(int i = 0; i < waypoints_len; i++) {
    //     for(int j = 0; j < waypoints_len; j++) {
    //         std::cout << waypoints_map[i][j];
    //     }
    //     std::cout << std::endl;
    // }

    // vector<string> programs = { "roygbv", "vbgyor", "vvvvvv" };
    vector<string> programs = { "orbvbrvbovbrbvrbbvgbrroogroogbvrgrvgvbvobboovbobbogbgrrvrgrvbogvgbgvbobvrobrvggbrvvbovbvbvvrvovvgrvrgrgoovvgrogbvogvgbbvovgggrvgvgggogovvgoorvgovvvvgrvbgggorbgogbovovvggvgorvvvorbrbrrbbgogggboroggrrgbvrrrbovvrvggvbovgrrrvvovgoovvobovggrrvbvobbvrvggvbovbvgogbrrorogrbrvvgrvgoborbbroogogovvovvoogovbrrovvbobrvgvooovgvvobrovgvgvvbvgvbrbvvbrorvogbbrrgbbbgrbbgvggobrvbbboggororvvgbobvvoogbrgrogrrrvorvgborvbobvvrbbbrgbbrbvbvgbvvvggorvgrvrbgorogrvvrbvvogbobggvgvgrvggoogggvgvvrvbgvvgbvovvrbbrvggbbvvgbgbgoorgobbvbobrorvobvovvvrrgovrgvvbgggrrrggbgrgrrggvorvgvovobrgbvgrgggbvvogbgoovbgbgrbgvgrvbvrvvovvrvoborovvrrbvvgobbrborvogrvbbrgbrbrbrbbbgbbovvrbvgvvobgboogrrgvogrvoorvobgroovrrgrobvvgovbvovggrovovgvvbggrvrrgvgbbrvrbvrogbrgbvoovvbovovbrvrrororvvbbvrvbgvvgobbgvovvbvbogvvrrrvbbvvgvbrgborgrvrboovvgbvbrvbrvorrrorrrvvobovbobobrbbbgbgvgggbrgvrrvggrogvbgvbrrvbrbobrrvrgogooggovovvrrrobvgrgooggvgogrrooovgrovgvrbgvogovgvogorobogvgrrogbgvgovbvbbvbgbbvvgoovvvgrgvgbvoborrorvbbvbvgbvvogboogogvobgggroogro" };
    for(string program : programs) {
        int total_distance = calc_travel_distance(program, waypoints_map, waypoints);
        std::cout << "Program: " << program << " " << "Traveled: " << total_distance << std::endl;
    }

    return 0;
}
