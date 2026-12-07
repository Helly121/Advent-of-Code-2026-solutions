#include <bits/stdc++.h>
using namespace std;

// PART 1: Find SHOVEL coordinates
void part1(vector<string> &instructions) {

    unordered_map<string, pair<int, int>> mp;

    bool found = false;

    // Keep processing until SHOVEL is found
    while(!found) {

        bool progress = false;

        for(string line : instructions) {

            stringstream ss(line);
            string name, word;

            ss >> name >> word;

            // Example: A is at 10606,13707
            // name = "A", word = "is"
            if(word == "is") {

                ss >> word;

                // TYPE 1: Absolute coordinates
                // Example: A is at 10606,13707
                // Directly store A's coordinates in the map
                if(word == "at") {

                    int x, y;
                    char comma;

                    ss >> x >> comma >> y;

                    // Only insert if the location is not already known
                    if(mp.find(name) == mp.end()) {
                        mp[name] = {x, y};
                        progress = true;
                    }
                }

                // TYPE 2: Relative coordinates
                // Example: B is +17,-161 from A
                // B's coordinates = A's coordinates + (17,-161)
                else if(word[0] == '+' || word[0] == '-') {

                    // word = "+17,-161"
                    // Separate X and Y offsets using the comma
                    int comma = word.find(',');

                    int dx = stoi(word.substr(0, comma));       // +17
                    int dy = stoi(word.substr(comma + 1));      // -161

                    string from, parent;

                    ss >> from >> parent;  // from = "from", parent = "A"

                    // Calculate only if parent coordinates are known
                    if(mp.find(parent) != mp.end() &&
                       mp.find(name) == mp.end()) {

                        int x = mp[parent].first + dx;
                        int y = mp[parent].second + dy;

                        mp[name] = {x, y};

                        progress = true;
                    }
                }

                // TYPE 3: Midpoint coordinates
                // Example: D is between E and B
                // D is exactly halfway between E and B
                else if(word == "between") {

                    string first, andWord, second;

                    ss >> first >> andWord >> second;

                    // Calculate only if both locations are known
                    if(mp.find(first) != mp.end() &&
                       mp.find(second) != mp.end() &&
                       mp.find(name) == mp.end()) {

                        int x = (mp[first].first + mp[second].first) / 2;
                        int y = (mp[first].second + mp[second].second) / 2;

                        mp[name] = {x, y};

                        progress = true;
                    }
                }
            }

            // Check whether SHOVEL has been calculated
            if(mp.find("SHOVEL") != mp.end()) {

                found = true;
                break;
            }
        }

        // No new locations were calculated in this pass
        // Therefore, SHOVEL cannot be resolved
        if(!progress && !found) {
            cout << "SHOVEL coordinates could not be determined" << endl;
            return;
        }
    }

    cout << "Part 1 - SHOVEL coordinates: "
         << mp["SHOVEL"].first << ","
         << mp["SHOVEL"].second << endl;
}


// PART 2: Find X coordinates
// Every instruction is a linear equation, so solve them all together
// with Gaussian elimination instead of propagating forward.
void part2(vector<string> &instructions) {

    unordered_map<string, int> id;
    auto getId = [&](const string &s) {
        auto it = id.find(s);
        if(it != id.end()) return it->second;
        int k = id.size();
        id[s] = k;
        return k;
    };

    // Each equation: sparse coefficients, rhsX, rhsY
    struct Eq { vector<pair<int, double>> co; double rx, ry; };
    vector<Eq> eqs;

    for(string &line : instructions) {
        stringstream ss(line);
        string name, word;
        ss >> name >> word >> word;
        int n = getId(name);

        if(word == "at") {                      // n = (x, y)
            int x, y; char c;
            ss >> x >> c >> y;
            eqs.push_back({{{n, 1}}, (double)x, (double)y});
        }
        else if(word[0] == '+' || word[0] == '-') {   // n - parent = (dx, dy)
            int comma = word.find(',');
            int dx = stoi(word.substr(0, comma));
            int dy = stoi(word.substr(comma + 1));
            string from, parent;
            ss >> from >> parent;
            int p = getId(parent);
            eqs.push_back({{{n, 1}, {p, -1}}, (double)dx, (double)dy});
        }
        else if(word == "between") {            // 2n - a - b = 0
            string a, andWord, b;
            ss >> a >> andWord >> b;
            eqs.push_back({{{n, 2}, {getId(a), -1}, {getId(b), -1}}, 0, 0});
        }
    }

    int m = eqs.size(), n = id.size();

    // Augmented matrix [A | bx | by]
    vector<vector<double>> M(m, vector<double>(n + 2, 0));
    for(int i = 0; i < m; i++) {
        for(auto &[v, c] : eqs[i].co) M[i][v] += c;
        M[i][n] = eqs[i].rx;
        M[i][n + 1] = eqs[i].ry;
    }

    // Reduced row echelon form
    const double EPS = 1e-9;
    vector<int> pivotRowOf(n, -1);
    int row = 0;
    for(int col = 0; col < n && row < m; col++) {
        int best = row;
        for(int i = row + 1; i < m; i++)
            if(fabs(M[i][col]) > fabs(M[best][col])) best = i;
        if(fabs(M[best][col]) < EPS) continue;          // free column

        swap(M[row], M[best]);
        double pv = M[row][col];
        for(double &v : M[row]) v /= pv;

        for(int i = 0; i < m; i++) {
            if(i == row || fabs(M[i][col]) < EPS) continue;
            double f = M[i][col];
            for(int j = col; j < n + 2; j++) M[i][j] -= f * M[row][j];
        }
        pivotRowOf[col] = row++;
    }

    if(!id.count("X")) {
        cout << "X coordinates could not be determined" << endl;
        return;
    }
    int x = id["X"];
    int r = pivotRowOf[x];

    // X is uniquely determined only if its pivot row has no free-column terms
    bool unique = (r != -1);
    if(unique)
        for(int j = 0; j < n; j++)
            if(j != x && fabs(M[r][j]) > EPS) { unique = false; break; }

    if(!unique) {
        cout << "X coordinates could not be determined" << endl;
        return;
    }

    cout << "Part 2 - X coordinates: "
         << llround(M[r][n]) << ","
         << llround(M[r][n + 1]) << endl;
}


int main() {

    ifstream file("input.txt");

    vector<string> instructions;
    string line;

    // Read all instructions into a vector
    while(getline(file, line)) {
        instructions.push_back(line);
    }

    part1(instructions);
    part2(instructions);

    return 0;
}
