#include<bits/stdc++.h>
using namespace std;
int val = -1;
vector<vector<int>> adj;

vector<int> solution(int n, vector<vector<int>> roads, vector<int> sources, int destination) {
    vector<int> answer;
    vector<int> dist;
    dist.assign(n+1,-1);
    adj.clear();
    adj.assign(n + 1, {});
    for(auto road : roads) {
        adj[road[0]].push_back(road[1]);        
        adj[road[1]].push_back(road[0]);
    }
    dist[destination] = 0;

    queue<int> q;
    q.push(destination);
    while(!q.empty()) {
        auto cur = q.front();
        q.pop();
        
        for(auto nxt : adj[cur]) {
            if(dist[nxt] != -1) continue;
            dist[nxt] = (dist[cur]+1);
            q.push(nxt);
        }
    }
    for(auto n :sources) {
        answer.push_back(dist[n]);
    }
    
    return answer;
}
