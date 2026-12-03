#include <fstream>
#include <iostream>
#include <string>
#include <map>
#include <array>

using namespace std;

void print_array(int *arr) {
    int arr_size = 3;
    std::cout << "[";
    for(int i = 0; i < arr_size; i++) {
        std::cout << *(arr + i) << ", ";
    }
    std::cout << "]" << std::endl;
}

map<string, int> count_occurences_file(string fname) {
    map<string, int> counts;

    std::ifstream f(fname);
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        // TODO learn exceptions
    }

    std::string s;

    // Read each line from the file
    while (std::getline(f, s))
        if(counts.find(s) != counts.end()) {
            counts[s] += 1;
        } else {
            counts[s] = 1;
        }

    // Close the file
    f.close();

    return counts;
}
void populate_top_n(map<string, int> &counts, int* common_ids, int n, bool ascending) {
    int common_counts[n] = { };

    for(auto it = counts.begin(); it != counts.end(); it++) {

        int int_id = stoi(it->first);
        int id_count = it->second;
        for(int i = 0; i < n; i++) {
            bool cond;
            if(ascending) {
                cond = (id_count < common_counts[i]) || (common_counts[i] == 0); // least common
            } else {
                cond = id_count > common_counts[i]; // most common
            }
            if(cond) {
                for(int j = n - 1; j > i; j--) {
                    common_ids[j] = common_ids[j-1];
                    common_counts[j] = common_counts[j-1];
                }
                common_ids[i] = int_id;
                common_counts[i] = id_count;
                break;
            }
        }
    }

}

int main() {
    string input_fname = "./data/final.txt";
    int n = 3;

    auto counts = count_occurences_file(input_fname);

    int most_common_ids[n] = { };
    populate_top_n(counts, most_common_ids, n, true);

    int ans = 1;
    for(auto id : most_common_ids) {
        std::cout << "Most common IDs: " << id << std::endl;
        ans = ans * id;
    }
    std::cout << "Most common IDs product: " << ans << std::endl;

    std::cout << "\n";

    int least_common_ids[n] = { };
    populate_top_n(counts, least_common_ids, n, false);

    ans = 1;
    for(auto id : least_common_ids) {
        std::cout << "Least common IDs: " << id << std::endl;
        ans = ans * id;
    }
    std::cout << "Least common IDs product: " << ans << std::endl;


    return 0;
}
