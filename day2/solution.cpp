
#include <bits/stdc++.h>
using namespace std;

// Calculate forward distance between current and target colors
int getDistance(int current, int target) {

    int distance = (target - current + 6) % 6;

    // Same color means moving one complete cycle
    if(distance == 0) {
        distance = 6;
    }

    return distance;
}

// Part 1: Follow instructions in their original order
long long part1(string &input) {

    string colors = "roygbv";

    int current = 0;  // Robot starts at red
    long long total = 0;

    for(char ch : input) {

        int target = colors.find(ch);

        int distance = getDistance(current, target);

        total += distance;

        // Update robot's current position
        current = target;
    }

    return total;
}

// Part 2: Rearrange instructions to maximize total distance
long long part2(string &input) {

    string colors = "roygbv";

    vector<int> freq(6, 0);

    // Count frequency of each color
    for(char ch : input) {
        int index = colors.find(ch);
        freq[index]++;
    }

    int current = 0;  // Robot starts at red
    long long total = 0;

    // Use every instruction exactly once
    for(int i = 0; i < input.size(); i++) {

        int maxDistance = -1;
        int bestTarget = -1;

        // Find the available instruction giving maximum distance
        for(int j = 0; j < 6; j++) {

            if(freq[j] > 0) {

                int distance = getDistance(current, j);

                if(distance > maxDistance) {
                    maxDistance = distance;
                    bestTarget = j;
                }
            }
        }

        // Execute the selected instruction
        total += maxDistance;
        freq[bestTarget]--;

        // Update robot's current position
        current = bestTarget;
    }

    return total;
}

int main() {

    ifstream file("input.txt");

    string input;
    char c;

    while(file >> c) {
        input.push_back(c);
    }

    cout << "Part 1: " << part1(input) << endl;

    cout << "Part 2: " << part2(input) << endl;

    return 0;
}
