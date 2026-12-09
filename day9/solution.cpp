#include <bits/stdc++.h>
using namespace std;

// Directions: U, R, D, L
const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};
const int DIR[] = {1, 2, 4, 8};
const int OPP[] = {4, 8, 1, 2};

int main() {
    vector<string> grid;
    string s;
    while (cin >> s) grid.push_back(s);

    int n = grid.size();
    int m = grid[0].size();

    auto shapeMask = [](char c) -> int {
        switch (c) {
            case '|': return 5;
            case '-': return 10;
            case 'F': return 6;
            case '7': return 12;
            case 'L': return 3;
            case 'J': return 9;
        }
        return 0;
    };
    long long cost[16] = {};
    char maskShape[16] = {};
    cost[5] = 2;  maskShape[5] = '|';
    cost[10] = 3; maskShape[10] = '-';
    cost[6] = 5;  maskShape[6] = 'F';
    cost[12] = 7; maskShape[12] = '7';
    cost[3] = 11; maskShape[3] = 'L';
    cost[9] = 13; maskShape[9] = 'J';

    // cand[i][j]: 16-bit set, bit k set if shape mask k is still possible
    vector<vector<unsigned>> cand(n, vector<unsigned>(m, 0));
    unsigned all = 0;
    for (int mk : {5, 10, 6, 12, 3, 9}) all |= 1u << mk;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#') continue;
            cand[i][j] = (grid[i][j] == '.') ? all : (1u << shapeMask(grid[i][j]));
        }

    // Can some candidate connect towards `side`? Can some candidate not?
    auto canConn = [&](unsigned set, int side) {
        for (int k = 0; k < 16; k++)
            if ((set >> k & 1) && (k & side)) return true;
        return false;
    };
    auto canNot = [&](unsigned set, int side) {
        for (int k = 0; k < 16; k++)
            if ((set >> k & 1) && !(k & side)) return true;
        return false;
    };

    // Worklist (AC-3 style) propagation: O(n*m) total
    vector<vector<char>> inQ(n, vector<char>(m, 1));
    deque<pair<int, int>> q;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (grid[i][j] != '#') q.push_back({i, j});

    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop_front();
        inQ[i][j] = 0;

        unsigned old = cand[i][j], now = 0;
        for (int mask = 0; mask < 16; mask++) {
            if (!(old >> mask & 1)) continue;
            bool ok = true;
            for (int d = 0; d < 4 && ok; d++) {
                int nr = i + dr[d], nc = j + dc[d];
                bool connects = mask & DIR[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m || grid[nr][nc] == '#') {
                    if (connects) ok = false;
                } else {
                    unsigned nb = cand[nr][nc];
                    ok = connects ? canConn(nb, OPP[d]) : canNot(nb, OPP[d]);
                }
            }
            if (ok) now |= 1u << mask;
        }

        if (now != old) {
            cand[i][j] = now;
            for (int d = 0; d < 4; d++) {
                int nr = i + dr[d], nc = j + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                if (grid[nr][nc] == '#' || inQ[nr][nc]) continue;
                inQ[nr][nc] = 1;
                q.push_back({nr, nc});
            }
        }
    }

    // Total printing time = sum(cost * (1 + row + 1000 * col)) over known traces
    long long ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '#' || __builtin_popcount(cand[i][j]) != 1) continue;
            int mask = __builtin_ctz(cand[i][j]);
            grid[i][j] = maskShape[mask];
            ans += cost[mask] * (1LL + i + 1000LL * j);
        }

    for (auto& row : grid) cout << row << "\n";
    cout << "\nTotal printing time: " << ans << "\n";
}