#include <bits/stdc++.h>

using namespace std;

long long solution(int n, vector<int> works) {
    priority_queue<int> pq;
    long long answer = 0;
    
    for(auto c : works) pq.push(c);
    
    while(n != 0) {
        auto c = pq.top();
        pq.pop();
        //cout << c << endl;
        if(c == 0) break;
        c--;
        pq.push(c);
        n--;        
    }
    cout <<endl;
    while(!pq.empty()) {
        auto c = pq.top();
        //cout << c <<endl;
        answer += pow(c,2);
        pq.pop();
    }
    
    return answer;
}
