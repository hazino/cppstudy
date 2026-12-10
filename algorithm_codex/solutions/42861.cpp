#include <bits/stdc++.h>
using namespace std;
vector<int> parent;
vector<int> group;
int findRoot(int n) {
    if(n == parent[n]) {
        return n;
    }    
    return parent[n] = findRoot(parent[n]);
}

void unionRoot(int a, int b){
    parent[b] = a;
}

int solution(int n, vector<vector<int>> costs) {\
    int answer = 0;
    parent.clear();
    parent.assign(n,0);
    group.assign(n,1);
    iota(parent.begin(), parent.end(), 0);
    sort(costs.begin(), costs.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[2] < b[2];
    });
    int cnt = 0;
    for(auto c : costs) {
        auto a = findRoot(c[0]);
        auto b = findRoot(c[1]);
        auto cost = c[2];
        
        if( a == b ) continue;
        if( group[a] < group[b]) swap(a,b);
        unionRoot(a,b);
        group[a] += group[b];
        cnt++;
        answer += cost;
        if(cnt == n-1) break;
    }   

    return answer;
}
