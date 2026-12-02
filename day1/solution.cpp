#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <array>

using namespace std;

string input_fname = "./data/final.txt";

void print_array(int *arr) {
    int arr_size = 3;
    std::cout << "[";
    for(int i = 0; i < arr_size; i++) {
        std::cout << *(arr + i) << ", ";
    }
    std::cout << "]" << std::endl;
}

int main() {
    // Open the text file for reading
    std::ifstream f(input_fname);

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::string s;
    map<string, int> counts;

    // Read each line from the file
    while (std::getline(f, s))
        if(counts.find(s) != counts.end()) {
            counts[s] += 1;
        } else {
            counts[s] = 1;
        }

    // Close the file
    f.close();

    // print counts
    for(pair c : counts) {
        std::cout << "ID: " << c.first << " Count: " << c.second << std::endl;
    }

    // find 3 most common IDs
    int arr_size = 3;
    int common_ids[arr_size] = { 0, 0, 0 };
    int common_counts[arr_size] = { 0, 0, 0 };
    for(auto it = counts.begin(); it != counts.end(); it++) {

        int int_id = stoi(it->first);
        int id_count = it->second;
        for(int i = 0; i < arr_size; i++) {
            // if(id_count > common_counts[i]) { // most common
            if((id_count < common_counts[i]) || (common_counts[i] == 0)) { // least common
                for(int j = arr_size - 1; j > i; j--) {
                    common_ids[j] = common_ids[j-1];
                    common_counts[j] = common_counts[j-1];
                }
                common_ids[i] = int_id;
                common_counts[i] = id_count;
                break;
            }
        }
    }

    int ans = 1;

    for(auto id : common_ids) {
        std::cout << "most common IDs: " << id << std::endl;
        ans = ans * id;
    }

    std::cout << "Final answer: " << ans << std::endl;

    return 0;
}
