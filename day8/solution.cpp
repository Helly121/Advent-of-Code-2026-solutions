#include <bits/stdc++.h>
using namespace std;


const string SEED = "nrjgmfpv";
const long long PASS_START = 1492;
const int PASS_LEN = 16;

string part1(const string &seed, long long passStart, int passLen) {

    string pass = seed;
    long long cur = 1; // current step number

    // Extend the string until it contains the required password
    while ((long long)pass.size() < passStart - 1 + passLen) {

        // Take cur characters starting from index cur-1 and reverse them
        string curr = pass.substr(cur - 1, cur);
        reverse(curr.begin(), curr.end());

        pass += curr;
        cur++;
    }

    // Convert the 1-based password start to 0-based indexing
    return pass.substr(passStart - 1, passLen);
}


// Length of the string after completing step k
long long lengthAfterStep(const string &seed, long long k) {
    return (long long)seed.size() + (k * (k + 1)) / 2;
}

// Find the character at a given 0-based position without building the string
char getChar(const string &seed, long long pos) {

    // Character belongs to the original seed
    if (pos < (long long)seed.size()) {
        return seed[pos];
    }

    long long low = 1, high = 1;

    // Find an upper bound for binary search
    while (lengthAfterStep(seed, high) <= pos) {
        high *= 2;
    }

    // Find the step in which this position was appended
    while (low < high) {

        long long mid = low + (high - low) / 2;

        if (lengthAfterStep(seed, mid) > pos) {
            high = mid;
        }
        else {
            low = mid + 1;
        }
    }

    long long k = low;

    // Find the corresponding index in the string before step k
    long long oldLen = (long long)seed.size() + (k - 1) * k / 2;
    long long offset = pos - oldLen;

    // Appended block is reversed, so map the position backwards
    long long originalIndex = 2 * k - 2 - offset;

    // Recursively trace the character to an earlier position
    return getChar(seed, originalIndex);
}

string part2(const string &seed, long long passStart, int passLen) {

    // Updated password start from the security protocol
    passStart += 100000000000000LL;

    string ans;

    // Retrieve each password character independently
    for (long long i = passStart - 1; i < passStart - 1 + passLen; i++) {
        ans += getChar(seed, i);
    }

    return ans;
}
int main() {

    cout << "Part 1: " << part1(SEED, PASS_START, PASS_LEN) << endl;
    cout << "Part 2: " << part2(SEED, PASS_START, PASS_LEN) << endl;

    return 0;
}