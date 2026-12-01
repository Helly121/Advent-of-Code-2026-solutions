
#include <stdio.h>
#include <queue>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

using namespace std;

vector<int> highestFrequeny(vector<int> &input);
vector<int> lowestFrequeny(vector<int> &input);

int main(){

    ifstream file("input.txt");

    vector<int> input;
    int x;

    // extraction operator >> reads from file, converts it into int and stores in variable x
    while(file >> x){
        input.push_back(x);
    }

    int multiplied_ans_high_freq = 1;
    vector<int> ans_high = highestFrequeny(input);

    cout << "The 3 elements with most frequency are : ";

    for(auto num : ans_high){
        cout << " "<< num;
        multiplied_ans_high_freq *= num;
    }

    cout << endl << "Answer after multiplying the 3 numbers with highest frequency is : " << multiplied_ans_high_freq << endl;

    int multiplied_ans_low_freq = 1;
    vector<int> ans_low = lowestFrequeny(input);

    cout << "The 3 elements with least frequency are : ";

    for(auto num : ans_low){
        cout << " " << num;
        multiplied_ans_low_freq *= num;
    }

    cout << endl << "Answer after multiplying the 3 numbers with lowest frequency is : " << multiplied_ans_low_freq << endl;

    return 0;
}

vector<int> lowestFrequeny(vector<int> &input){

    // element -> freq
    unordered_map<int, int> freq;
    
    for(auto num : input){
        freq[num]++;
    }

    // freq, val (least occuring at top now)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    for(auto it : freq){
        pq.push({it.second, it.first});
    }

    vector<int> ans;

    for(int i = 0; i < 3 && !pq.empty(); i++){
        int element = pq.top().second;
        ans.push_back(element);
        pq.pop();
    }

    return ans;
}

vector<int> highestFrequeny(vector<int> &input){

    // element -> freq
    unordered_map<int, int> freq;
    
    for(auto num : input){
        freq[num]++;
    }

    // freq, val
    priority_queue<pair<int, int>> pq;

    for(auto it : freq){
        pq.push({it.second, it.first});
    }

    vector<int> ans;

    for(int i = 0; i < 3 && !pq.empty(); i++){
        int element = pq.top().second;
        ans.push_back(element);
        pq.pop();
    }

    return ans;
}
