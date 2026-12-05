
#include <bits/stdc++.h>
using namespace std;


// Apply the selected button to the current value
long long applyButton(long long value, string button, long long limit) {

    __int128 newValue = value;

    // Convert decimal value into octal representation
    if(button == "oct") {

        if(value == 0) {
            return 0;
        }

        string octal = "";
        long long temp = value;

        while(temp > 0) {
            int remainder = temp % 8;
            octal += to_string(remainder);
            temp /= 8;
        }

        reverse(octal.begin(), octal.end());

        // Interpret the octal digits as a decimal integer
        newValue = stoll(octal);
    }

    // Remove the rightmost digit
    else if(button == "bksp") {
        newValue = value / 10;
    }

    // Multiplication
    else if(button[0] == '*') {

        long long num = stoll(button.substr(1));

        newValue = (__int128)value * num;
    }

    // Division (floor division)
    else if(button[0] == '/') {

        long long num = stoll(button.substr(1));

        newValue = value / num;
    }

    // Replace all occurrences of one digit with another
    else if(button.find("->") != string::npos) {

        string s = to_string(value);

        char from = button[0];
        char to = button[3];

        for(int i = 0; i < s.size(); i++) {

            if(s[i] == from) {
                s[i] = to;
            }
        }

        newValue = stoll(s);
    }

    // Append a digit
    else {

        long long digit = stoll(button);

        if(value == 0) {
            newValue = digit;
        }
        else {
            newValue = (__int128)value * 10 + digit;
        }
    }

    // If the operation exceeds the allowed limit,
    // the microwave ignores the button press.
    if(newValue > limit) {
        return value;
    }

    return (long long)newValue;
}


// Part 1
// Generate every number reachable in at most 3 presses
void recursion(long long value, int presses,
               vector<string> &buttons,
               set<long long> &reachable) {

    reachable.insert(value);

    if(presses == 3) {
        return;
    }

    for(string button : buttons) {

        long long newValue = applyButton(value, button, LLONG_MAX);

        recursion(newValue, presses + 1, buttons, reachable);
    }
}


long long part1(vector<string> &buttons) {

    set<long long> reachable;
    recursion(0, 0, buttons, reachable);

    long long sum = 0;

    for(long long num : reachable) {
        sum += num;
    }

    cout << "Part 1 distinct numbers: " << reachable.size() << endl;
    return sum;
}


// Part 2
// Generate every reachable number using BFS
long long part2(vector<string> &buttons) {

    // Only numbers from 0 to 9999 are possible
    vector<bool> visited(10000, false);

    queue<int> q;

    // Starting state
    q.push(0);
    visited[0] = true;

    while(!q.empty()) {

        int value = q.front();
        q.pop();

        // Try every available button
        for(string button : buttons) {

            // Apply the button with a maximum limit of 9999
            long long newValue = applyButton(value, button, 9999);

            // Explore only previously unvisited states
            if(!visited[newValue]) {

                visited[newValue] = true;
                q.push(newValue);
            }
        }
    }

    // Calculate the sum of all reachable numbers
    long long sum = 0;
    int count = 0;

    for(int i = 0; i <= 9999; i++) {

        if(visited[i]) {
            sum += i;
            count++;
        }
    }

    cout << "Part 2 distinct numbers: " << count << endl;

    return sum;
}


int main() {

    ifstream file("input.txt");

    vector<string> buttons;
    string button;

    // Read buttons from input.txt
    while(file >> button) {

        // Remove opening and closing square brackets
        button = button.substr(1, button.size() - 2);

        buttons.push_back(button);
    }

    cout << "Number of buttons: " << buttons.size() << endl;

    cout << "\nPart 1: " << part1(buttons) << endl;

    cout << "\nPart 2: " << part2(buttons) << endl;

    return 0;
}
