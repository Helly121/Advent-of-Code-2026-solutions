
#include <bits/stdc++.h>
using namespace std;

// Part 1: Count grid-aligned squares -> O(n^4)
int part1(vector<string> &grid) {

    int n = grid.size();
    int m = grid[0].size();

    int sq_count = 0;

    for(int r1 = 0; r1 < n; r1++) {
        for(int r2 = r1 + 1; r2 < n; r2++) {

            for(int c1 = 0; c1 < m; c1++) {
                for(int c2 = c1 + 1; c2 < m; c2++) {

                    // Check whether the four corners form a square
                    if(r2 - r1 == c2 - c1) {

                        if(grid[r1][c1] == '#' &&
                           grid[r1][c2] == '#' &&
                           grid[r2][c1] == '#' &&
                           grid[r2][c2] == '#') {

                            sq_count++;
                        }
                    }
                }
            }
        }
    }

    return sq_count;
}

// Part 2: Count squares at any rotation
long long part2(vector<string> &grid) {

    int n = grid.size();       
    int m = grid[0].size();   

    long long sq_count = 0;    

    // Treat every tree as the first corner of a square
    for(int r = 0; r < n; r++) {
        for(int c = 0; c < m; c++) {

            if(grid[r][c] != '#') {
                continue;
            }

            // (dx, dy) is one side of the square, from the first corner:
            // dx = change in row, dy = change in column.
            // Negative values allow the side to point in any direction.
            for(int dx = -n; dx <= n; dx++) {
                for(int dy = -m; dy <= m; dy++) {

                    // A side of length zero does not form a square
                    if(dx == 0 && dy == 0) {
                        continue;
                    }

                    // Rotating the side (dx, dy) by 90 degrees gives (-dy, dx),
                    // which is the other side from the first corner.

                    // Second corner: first corner + side
                    int r2 = r + dx;
                    int c2 = c + dy;

                    // Third (opposite) corner: first corner + both sides
                    int r3 = r + dx - dy;
                    int c3 = c + dy + dx;

                    // Fourth corner: first corner + rotated side
                    int r4 = r - dy;
                    int c4 = c + dx;

                    // Skip if any corner that lies outside the grid
                    if(r2 < 0 || r2 >= n || c2 < 0 || c2 >= m ||
                       r3 < 0 || r3 >= n || c3 < 0 || c3 >= m ||
                       r4 < 0 || r4 >= n || c4 < 0 || c4 >= m) {
                        continue;
                    }

                    // The first corner is already a tree, so check the other three
                    if(grid[r2][c2] == '#' &&
                       grid[r3][c3] == '#' &&
                       grid[r4][c4] == '#') {

                        sq_count++;
                    }
                }
            }
        }
    }

    // Each square is found 4 times: once with each of its corners
    // as the first corner (we always rotate in the same direction)
    return sq_count / 4;
}

int main() {

    ifstream file("input.txt");

    vector<string> grid;
    string line;

    while(getline(file, line)) {
        grid.push_back(line);
    }

    int n = grid.size();
    int m = grid[0].size();

    cout << "Dimensions of grid : " << n << " X " << m << endl;

    cout << "Part 1: " << part1(grid) << endl;
    cout << "Part 2: " << part2(grid) << endl;

    return 0;
}
