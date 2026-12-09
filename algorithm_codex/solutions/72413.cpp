#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll ENF = LLONG_MAX / 4;
struct node {
    int path;
    int index;
    bool operator<(const node& other) const{
        if(path!= other.path) {
            return path > other.path;
        }
        return index > other.index;
    }
};

bool checkSummit[50005] = {false};
bool checkGate[50005]={false};
vector<int> solution(int n, vector<vector<int>> paths,
                     vector<int> gates, vector<int> summits) {
    vector<vector<pair<int, int>>> adj(n + 1);
    
    memset(checkSummit, 0, sizeof(checkSummit));
    memset(checkGate, 0, sizeof(checkGate));
    for(auto n :summits) checkSummit[n] = true;    
    
    // 실수부분
    // int bestSummit = 50000;
    // int bestIntensity = 200000;
    for(auto path : paths) {
        auto a = path[0];
        auto b = path[1];
        auto d = path[2];
        adj[a].push_back({b,d});
        adj[b].push_back({a,d});
    }
    
    vector<ll> dist(n+1, ENF);
    priority_queue<node> pq;
    for (auto gate : gates) {        
        checkGate[gate] = true;
        pq.push({0,gate});
        dist[gate] = 0;        
    }
    
    while(!pq.empty()) {
            auto [path, cur] = pq.top();
            pq.pop();        
            if(path > dist[cur]) continue;
            if(checkSummit[cur]) continue;
            for(auto [nxt, npath]  : adj[cur]) {
                if(dist[nxt] <= max(path,npath)) continue;
                if(checkGate[nxt]) continue;
                dist[nxt] = max(npath,path);
                pq.push({max(npath,path), nxt});
                //cout << "cur:" << cur << "next: " << nxt;
                //cout << "max:" << max(npath,path) << endl;
            }
        }
    int bestSummit = INT_MAX;
    int bestIntensity = INT_MAX;

    for (int summit : summits) {
        if (dist[summit] < bestIntensity ||
            (dist[summit] == bestIntensity &&
             summit < bestSummit)) {
            bestIntensity = dist[summit];
            bestSummit = summit;
        }
    }
    
    return {bestSummit, bestIntensity};
}
