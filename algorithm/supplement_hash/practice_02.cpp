#include <bits/stdc++.h>
using namespace std;

bool solution(vector<string> phone_book) {
    bool answer = true;
    unordered_map<string, int> chk;
    for(auto n : phone_book) {
        int len = n.size();
        for(int i = 0; i <len; i++) {
            auto st = n.substr(0, i+1);
            chk[st]++;
        }
    }    
     for(auto n : phone_book) {
        if(chk.find(n) != chk.end()) {
            if(chk[n] > 1){
                answer = false;
            }
        }
     }
    return answer;
}
