#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

struct Edge {
    int u, v;
};

int V, E;
vector<Edge> edges;
vector<Edge> best_tree;
int max_leaves = -1;

struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    }
};

int count_leaves(const vector<Edge>& tree_edges) {
    vector<int> degree(V, 0);
    for (const auto& edge : tree_edges) {
        degree[edge.u]++;
        degree[edge.v]++;
    }
    int leaves = 0;
    for (int i = 0; i < V; ++i) {
        if (degree[i] == 1) {
            leaves++;
        }
    }
    return leaves;
}

void solve(int edge_idx, vector<Edge>& current_tree, DSU dsu, int edges_count) {
    if (edges_count == V - 1) {
        int leaves = count_leaves(current_tree);
        if (leaves > max_leaves) {
            max_leaves = leaves;
            best_tree = current_tree;
        }
        return;
    }
    if (edge_idx >= E || edges_count + (E - edge_idx) < V - 1) {
        return;
    }
    DSU dsu_copy = dsu;
    if (dsu_copy.unite(edges[edge_idx].u, edges[edge_idx].v)) {
        current_tree.push_back(edges[edge_idx]);
        solve(edge_idx + 1, current_tree, dsu_copy, edges_count + 1);
        current_tree.pop_back();
    }
    solve(edge_idx + 1, current_tree, dsu, edges_count);
}

int main() {
    // Menu wyboru pliku grafu
    cout << "=========================================\n";
    cout << " Wybierz graf do rozwiazania:\n";
    cout << " 1 - g8.txt\n";
    cout << " 2 - g16.txt\n";
    cout << " 3 - g30.txt\n";
    cout << "=========================================\n";
    cout << "Twoj wybor (1-3): ";

    int wybor;
    cin >> wybor;

    string nazwa_pliku = "";
    if (wybor == 1) nazwa_pliku = "g8.txt";
    else if (wybor == 2) nazwa_pliku = "g16.txt";
    else if (wybor == 3) nazwa_pliku = "g30.txt";
    else {
        cout << "Nieprawidlowy wybor!\n";
        return 1;
    }

    ifstream plik(nazwa_pliku);
    if (!plik.is_open()) {
        cout << "[BLAD] Nie udalo sie otworzyc pliku: " << nazwa_pliku << "\n";
        cout << "Upewnij sie, ze plik znajduje sie w tym samym folderze co main.cpp\n";
        system("pause");
        return 1;
    }

    if (!(plik >> V >> E)) return 0;
    edges.resize(E);
    for (int i = 0; i < E; ++i) {
        plik >> edges[i].u >> edges[i].v;
    }
    plik.close();

    cout << "\nWczytano graf z pliku " << nazwa_pliku << " (V=" << V << ", E=" << E << "). Obliczam...\n";

    vector<int> initial_deg(V, 0);
    for (const auto& e : edges) {
        initial_deg[e.u]++;
        initial_deg[e.v]++;
    }
    sort(edges.begin(), edges.end(), [&](const Edge& a, const Edge& b) {
        return (initial_deg[a.u] + initial_deg[a.v]) < (initial_deg[b.u] + initial_deg[b.v]);
        });

    DSU dsu(V);
    vector<Edge> current_tree;
    current_tree.reserve(V - 1);

    solve(0, current_tree, dsu, 0);

    cout << "\n-----------------------------------------\n";
    cout << "Objective value: " << max_leaves << "\n";
    for (const auto& edge : best_tree) {
        cout << "Edge: " << edge.u << " -- " << edge.v << "\n";
    }
    cout << "-----------------------------------------\n";

    system("pause");
    return 0;
}