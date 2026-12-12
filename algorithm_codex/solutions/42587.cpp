#include <bits/stdc++.h>

using namespace std;

int solution(vector<int> priorities, int location) {
    priority_queue<int> pq;
    int answer = 0;
    queue<pair<int,int>>q;
    int i = 0;
    for(auto n : priorities) {
        q.push({i++,n});
        pq.push(n);
    }    
    int cnt = 0;
    while(!q.empty()) {
        auto [idx, val] = q.front();
        q.pop();   
        if(pq.top() != val) {
            q.push({idx,val});
            //cout << '(' << idx << ',' << val <<')' <<endl;
        } else {
            answer++;
            // cout << "val:"<< val <<endl;
            // cout << "location:" <<location <<endl;
            // cout << "idx:" << idx <<endl; 
            //cout << answer << endl;
            pq.pop();
            if(location == idx) {
                break;
            }
        }
    }
    return answer;
}
