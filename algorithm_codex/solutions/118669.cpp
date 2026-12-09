#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll ENF = LLONG_MAX / 4;

vector<vector<pair<int,ll>>>adj;

auto dijkstra(int n, int a) {
    vector<ll> dist(n+1,ENF);
    priority_queue<pair<ll,int>>pq;
    dist[a] = 0;
    pq.push({0,a});

    while(!pq.empty()) {
        auto [fare, cur] = pq.top();
        pq.pop();
        if(dist[cur] < fare) continue;
        
        for(auto [nxt, nfare] : adj[cur]) {
            auto fsum = fare + nfare;
            if(fsum >= dist[nxt]) continue;
            dist[nxt] = fsum;
            pq.push({fsum, nxt});
        }
    }
    return dist;
}

int solution(int n, int s, int a, int b, vector<vector<int>> fares) {
    int answer = INT_MAX;
    adj.clear();
    adj.assign(n+1,{});
    for(auto n : fares) {
        adj[n[0]].push_back({n[1],n[2]});
        adj[n[1]].push_back({n[0],n[2]});
    }
    auto ss = dijkstra(n,s);
    auto aa = dijkstra(n,a);
    auto bb = dijkstra(n,b);
    for(int i = 1; i <=n; i++) {
        auto val = ss[i] + aa[i] + bb[i];
        if(val < answer) answer = val;
    }
    return static_cast<int>(answer);
}

