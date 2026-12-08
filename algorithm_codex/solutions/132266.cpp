#include<bits/stdc++.h>
using namespace std;
bool visited[100005];
int val = -1;
using pii = pair<int,int>;
vector<vector<int>> adj;

void dfs(const vector<vector<int>>& adj, int cur, int idx, int dest) {
    if(cur == dest) {       
        if(val == -1) val = idx;
        else if (val > idx) val = idx; 
        return;
    }
    
    for(auto road : adj[cur]) {
        if(visited[road] == false) {
            visited[road] = true;
            dfs(adj, road, idx+1, dest);            
            visited[road] = false;            
        } 
    }
}

vector<int> solution(int n, vector<vector<int>> roads, vector<int> sources, int destination) {
    vector<int> answer;
    memset(visited,0,sizeof(visited));
    adj.clear();
    adj.reserve(500000);
    queue<pair<int,int>> q;
    for(auto road : roads) {
        adj[road[0]].push_back(road[1]);        
        adj[road[1]].push_back(road[0]);
    }
    // for(auto n : sources) {
    //     visited[n] = true;
    //     val =  -1;      
    //     dfs(adj, n, 0, destination);
    //     answer.push_back(val);
    //     visited[n] = false;      
    // }

    for(auto n : sources) {
        bool solved = false;
        int val = 1e7;
        q.push({n,0});
        memset(visited,0,sizeof(visited));
        visited[n] = true;

        while(!q.empty()) {
            auto [cur, cnt] = q.front();
            q.pop();
            if(cur == destination) {
                if(val > cnt) val =cnt;
                solved = true;
            }
            for(auto road : adj[cur]) {                
                if(visited[road] == false) {
                    visited[road] = true;
                    q.push({road,cnt+1});
                } 
            }
        }
        if(!solved) answer.push_back(-1);
        else  answer.push_back(val);
        cout << endl;
    }
    
    return answer;
}
