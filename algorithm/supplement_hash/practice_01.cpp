#include <string>
#include <vector>
#include <bits/stdc++.h>
using namespace std;

unordered_map<string, int> chk;
string solution(vector<string> participant, vector<string> completion) {
    string answer = "";
    chk.clear();
    for(auto n : participant) {
        chk[n]++;
    }
    for(auto n : completion) {
        chk[n]--;
    }

    for(auto& [name, comp] : chk) {
        if(comp> 0) {
            answer = name;
            break;
        }       
    }    
    return answer;
}
