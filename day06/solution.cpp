#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <cmath>
#include <queue>
#include "util.h"

using namespace std;

class Graph {
    private:
        vector<vector<int>> adj_matrix = vector<vector<int>>(0, vector<int>(0, 0));
        map<string, int> id_to_idx { };
        map<string, pair<int, int>> id_to_coord;
        string top_left;

    public:
        Graph() = default;

        void add_edge(string &u, string &v) {
            // cout << "Adding edge: " << u << " -> " << v << std::endl;
            if(id_to_idx.find(u) == id_to_idx.end()) {
                id_to_idx[u] = id_to_idx.size();
            }
            if(id_to_idx.find(v) == id_to_idx.end()) {
                id_to_idx[v] = id_to_idx.size();
            }

            int new_size = id_to_idx.size();

            if(adj_matrix.size() < new_size) {
                // cout << "Increasing size from " << adj_matrix.size() << " to " << new_size << std::endl;
                for(int i = adj_matrix.size(); i < new_size; i++) {
                    adj_matrix.push_back(vector<int>(new_size));
                }

                for(int i = 0; i < new_size; i++) {
                    adj_matrix[i].resize(new_size, 0);
                }
            }

            int u_idx = id_to_idx[u];
            int v_idx = id_to_idx[v];

            adj_matrix[u_idx][v_idx] = 1;
            adj_matrix[v_idx][u_idx] = 1;
            }

        void print()
        {
            // Get the number of vertices
            cout << "Adjacency Matrix for the Graph: " << endl;

            print_map(id_to_idx);

            int n = adj_matrix.size();
            int m = adj_matrix[0].size();
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    cout << adj_matrix[i][j] << " ";
                }
                cout << endl;
            }
        }

        int get_degree(string& id) {
            int degree = 0;
            int id_idx = id_to_idx[id];
            for(int i = 0; i < adj_matrix.size(); i++) {
                degree += adj_matrix[id_idx][i];
            }

            return degree;
        }
        int get_degree(int idx) {
            int degree = 0;
            for(int i = 0; i < adj_matrix.size(); i++) {
                degree += adj_matrix[idx][i];
            }

            return degree;
        }

        vector<int> get_neighbor_idx(string& id) {
            // Return the indices of id's neighbors
            vector<int> adj_v = adj_matrix[id_to_idx[id]];

            vector<int> neighbor_idx;
            for(int i = 0; i < adj_v.size(); i++) {
                if(adj_v[i] == 1) {
                    neighbor_idx.push_back(i);
                }
            }

            return adj_v;
        }
        vector<int> get_neighbor_idx(int idx) {
            // Return the indices of id's neighbors
            vector<int> adj_v = adj_matrix[idx];

            vector<int> neighbor_idx;
            for(int i = 0; i < adj_v.size(); i++) {
                if(adj_v[i] == 1) {
                    neighbor_idx.push_back(i);
                }
            }

            return neighbor_idx;
        }

        string get_center() {

            calc_edgedists();

            int grid_dim = sqrt(adj_matrix.size());
            grid_dim = floor(grid_dim / 2);

            pair<int, int> center_cord = make_pair(grid_dim, grid_dim);

            cout << "center_cord: ";
            print_pair(center_cord);

            for(auto p : id_to_coord) {
                if(p.second == center_cord) {
                    return p.first;
                }
            }

            return "Error";
        }

        string reverse_idx(int idx) {
            for(auto p : id_to_idx) {
                if(p.second == idx) {
                    return p.first;
                }
            }

            return "Error in reverse_idx";
        }

        bool has_one_visited_neighbors(int idx, set<int> &visited) {
            vector<int> neighbors = get_neighbor_idx(idx);
            int num_intersection = 0;
            for(int neighbor_idx : neighbors) {
                if(visited.find(neighbor_idx) != visited.end()) {
                    num_intersection += 1;
                }
            }

            return num_intersection == 1;
        }

        void calc_edgedists() {
            int grid_size = sqrt(adj_matrix.size());

            int top_left;
            for(auto p : id_to_idx) {
                string id = p.first;
                if(get_degree(id) == 2) {
                    top_left = p.second;
                    break;
                }
            }

            set<int> visited;
            int row = 0;
            int col = 0;
            int row_start_idx;
            int curr;
            int next_node = top_left;
            while(true) {
                // print_map(id_to_coord);
                // cout << "Visited: ";
                // print_set(visited);
                curr = next_node;

                if(col == 0) { // beginning of new row
                    row_start_idx = curr;
                }

                if(visited.size() == 0) { // beginning of grid
                    cout << "grid begin" << endl;
                    id_to_coord[reverse_idx(curr)] = make_pair(0, 0);
                    visited.insert(curr);
                    col++;

                    auto neighbors = get_neighbor_idx(curr);

                    cout << "Neighbors of " << reverse_idx(curr) << " idx: " << curr << ": ";
                    print_1d_vector(neighbors);

                    // Pick a neighbor and set (0,1)
                    // The other one will later be set to (1,0)
                    next_node = neighbors[0];
                    continue;
                }

                if(col == grid_size - 1) { // end of row
                    cout << "End of row: " << reverse_idx(curr) << endl;
                    id_to_coord[reverse_idx(curr)] = make_pair(row, col);
                    col = 0;
                    row++;
                    if(row >= grid_size) {
                        // Last node in grid
                        break;
                    }
                    // Find the beginning of the next row
                    // It is the only unvisited neighbor of the first node in this row
                    vector<int> first_neighbors = get_neighbor_idx(row_start_idx);

                    cout << "first_neighbors of " << reverse_idx(row_start_idx) << " idx: " << row_start_idx;
                    print_1d_vector(first_neighbors);
                    cout << "[";
                    for(int i = 0; i < first_neighbors.size(); i++) {
                        cout << reverse_idx(first_neighbors[i]) << ", ";
                    }
                    cout << "]" << endl;

                    for(int n: first_neighbors) {
                        if(visited.find(n) == visited.end()) {
                            next_node = n;
                            visited.insert(curr);
                            break;
                        }
                    }
                    continue;
                }

                auto neighbors = get_neighbor_idx(curr);
                
                // cout << "Neighbors of " << reverse_idx(curr) << " idx: " << curr;
                // print_1d_vector(neighbors);
                // cout << "[";
                // for(int i = 0; i < neighbors.size(); i++) {
                //     cout << reverse_idx(neighbors[i]) << ", ";
                // }
                // cout << "]" << endl;
                
                for(int i = 0; i < neighbors.size(); i++) {
                    cout << "Examining neighbor: " << reverse_idx(neighbors[i]) << endl;
                    if(visited.find(neighbors[i]) != visited.end()) {
                        cout << "visited" << endl;
                        continue;
                    }
                    if(has_one_visited_neighbors(neighbors[i], visited)) { // same row
                        cout << "next_node of same row: " << reverse_idx(neighbors[i]) << endl;
                        next_node = neighbors[i];
                        break;
                    }
                    if(row == 0) {
                        cout << "row=0" << endl;
                        if((get_degree(neighbors[i]) != 4)) {
                            cout << "row=0 setting next_node as " << reverse_idx(neighbors[i]) << endl;
                            next_node = neighbors[i];
                            break;
                        }
                    }
                }
                id_to_coord[reverse_idx(curr)] = make_pair(row, col);
                col++;
                visited.insert(curr);
            }
        }

};

int main() {
    Graph G {};

    string input_fname = "./data/final.txt";

    std::ifstream f(input_fname);
    string line;

    while(std::getline(f, line)) {
        vector<string> split_line = split(line, "-");
        vector<string> to_edges = split(split_line[1], ",");

        for(int i = 0; i < to_edges.size(); i++) {
            G.add_edge(split_line[0], to_edges[i]);
        }
    }

    // G.print();

    string center_id = G.get_center();

    std::cout << "center_id: " << center_id << endl;

    return 0;
}
