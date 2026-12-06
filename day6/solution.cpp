#include <bits/stdc++.h>
using namespace std;

using Graph = unordered_map<int, unordered_set<int>>;

// BFS from a given source
unordered_map<int, int> bfs(int src, Graph &adj) {

    unordered_map<int, int> dist;
    queue<int> q;

    dist[src] = 0;
    q.push(src);

    while(!q.empty()) {

        int node = q.front();
        q.pop();

        for(int neighbour : adj[node]) {

            if(dist.find(neighbour) == dist.end()) {

                dist[neighbour] = dist[node] + 1;
                q.push(neighbour);
            }
        }
    }

    return dist;
}

// Part 1: Find the middle light
int part1(Graph &adj, unordered_set<int> &nodes) {

    queue<int> q;
    unordered_map<int, int> dist;

    // Start BFS from all boundary vertices
    for(int node : nodes) {

        if(adj[node].size() < 4) {

            dist[node] = 0;
            q.push(node);
        }
    }

    // Multi-source BFS
    while(!q.empty()) {

        int node = q.front();
        q.pop();

        for(int neighbour : adj[node]) {

            if(dist.find(neighbour) == dist.end()) {

                dist[neighbour] = dist[node] + 1;
                q.push(neighbour);
            }
        }
    }

    // Find the vertex farthest from the boundary
    int ans = -1;
    int maxDist = -1;

    for(auto &it : dist) {

        if(it.second > maxDist) {

            maxDist = it.second;
            ans = it.first;
        }
    }

    return ans;
}

// Part 2: Find coordinates of the target light.
//
// Idea: a Manhattan-distance triple from three lights does NOT identify a cell
// uniquely, so we embed the whole grid instead:
//   1. Pick a corner A (degree 2) and an adjacent corner B (distance N-1 from A).
//      Then every light has local coordinates
//          x = (dA - dB + (N-1)) / 2,   y = (dA + dB - (N-1)) / 2.
//   2. The real grid is that local grid after one of 8 rotations/reflections and
//      a translation. Try all 8; the translation is fixed by light 1, and the
//      right orientation is the one that also puts lights 2 and 3 correctly.
pair<int, int> part2(Graph &adj,
                     unordered_set<int> &nodes,
                     int target,
                     const array<pair<int, int>, 3> &ref) {

    int V = nodes.size();
    int N = (int) llround(sqrt((double) V));

    if(N * N != V) {
        return {-1, -1};
    }

    // Corner A: any light with exactly two wires
    int A = -1;
    for(int node : nodes) {
        if(adj[node].size() == 2) {
            A = node;
            break;
        }
    }
    if(A == -1) return {-1, -1};

    auto dA = bfs(A, adj);

    // Corner B: another corner on the same side as A (distance N-1 away)
    int B = -1;
    for(int node : nodes) {
        if(adj[node].size() == 2 && dA[node] == N - 1) {
            B = node;
            break;
        }
    }
    if(B == -1) return {-1, -1};

    auto dB = bfs(B, adj);

    // Local coordinates of every light
    unordered_map<int, pair<int, int>> local;
    for(int node : nodes) {

        int x = (dA[node] - dB[node] + (N - 1)) / 2;
        int y = (dA[node] + dB[node] - (N - 1)) / 2;

        local[node] = {x, y};
    }

    // Sanity check: every wire must join cells exactly one step apart
    for(int node : nodes) {
        for(int nb : adj[node]) {

            int d = abs(local[node].first  - local[nb].first) +
                    abs(local[node].second - local[nb].second);

            if(d != 1) return {-1, -1};
        }
    }

    pair<int, int> answer = {-1, -1};

    // Try all 8 orientations: optional swap of axes, then sign flips
    for(int swp = 0; swp < 2; swp++) {
        for(int sx = -1; sx <= 1; sx += 2) {
            for(int sy = -1; sy <= 1; sy += 2) {

                auto orient = [&](pair<int, int> p) -> pair<int, int> {

                    int a = swp ? p.second : p.first;
                    int b = swp ? p.first  : p.second;

                    return {sx * a, sy * b};
                };

                // Translation chosen so light 1 lands on its required spot
                auto o1 = orient(local[1]);
                int tx = ref[0].first  - o1.first;
                int ty = ref[0].second - o1.second;

                auto place = [&](int id) -> pair<int, int> {

                    auto o = orient(local[id]);
                    return {o.first + tx, o.second + ty};
                };

                if(place(2) != ref[1]) continue;
                if(place(3) != ref[2]) continue;

                auto candidate = place(target);

                // Lights 1, 2, 3 are not collinear, so only one orientation
                // can match; guard anyway against disagreement.
                if(answer.first != -1 && answer != candidate) {
                    return {-1, -1};
                }

                answer = candidate;
            }
        }
    }

    return answer;
}

int main(int argc, char **argv) {

    // Optional overrides (used only for testing on the puzzle's small example):
    //   ./solution [file] [target x1 y1 x2 y2 x3 y3]
    string path = (argc > 1) ? argv[1] : "input.txt";

    int target = 2026;
    array<pair<int, int>, 3> ref = {{{47, 30}, {29, 59}, {56, 35}}};

    if(argc >= 9) {
        target = stoi(argv[2]);
        ref = {{{stoi(argv[3]), stoi(argv[4])},
                {stoi(argv[5]), stoi(argv[6])},
                {stoi(argv[7]), stoi(argv[8])}}};
    }

    ifstream file(path);

    Graph adj;
    unordered_set<int> nodes;

    string line;

    // Build the complete undirected graph
    while(getline(file, line)) {

        if(line.empty()) continue;

        string left, right;
        stringstream ss(line);

        getline(ss, left, '-');
        getline(ss, right);

        int u = stoi(left);
        nodes.insert(u);

        stringstream ss2(right);
        string token;

        while(getline(ss2, token, ',')) {

            int v = stoi(token);
            nodes.insert(v);

            adj[u].insert(v);
            adj[v].insert(u);
        }
    }

    cout << "Total vertices: " << nodes.size() << endl;

    // Part 1
    cout << "Part 1: " << part1(adj, nodes) << endl;

    // Part 2
    auto ans = part2(adj, nodes, target, ref);

    if(ans.first != -1) {

        cout << "Part 2: " << ans.first << "," << ans.second << endl;
    }
    else {

        cout << "Part 2: No unique valid coordinate found" << endl;
    }

    return 0;
}