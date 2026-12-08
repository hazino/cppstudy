#include <string>
#include <vector>
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct node {
    node():x(0),y(0),z(0) {
        
    }
    node(int x,int y, int z) : x(x),y(y),z(z) {
        
    }
    int x, y, z;
    void init(){
        x = 0; y = 0; z = 0;
    }
    bool operator==(const node& other) {
        return other.x ==x&&other.y ==y;
    }
};
int dx[4]={0,1,0,-1};
int dy[4]={1,0,-1,0};
char grids[105][105];
bool visited[105][105];
int solution(vector<string> board) {
    memset(visited,0,sizeof(visited));
    memset(grids,0,sizeof(grids));
    queue<node> q;
    int answer = -1;
    node start; 
    int m = board.size();
    int n = 0;
    for(int i = 0 ; i < m; i++) {
        n = board[i].size();
        for(int j = 0; j < n; j++) {
            char c = board[i][j];
            grids[i][j] = c;
            if(c == 'R') {
                start.x = i;
                start.y = j;
            } 
        }
    }   
    q.push(start);
    visited[start.x][start.y] = true;
    bool solved = false; 
    while(!q.empty() && !solved) {
        auto cur = q.front();
        q.pop();
        for(int i = 0; i < 4; i ++) {
            auto cx = cur.x;
            auto cy = cur.y;
            auto cnt = cur.z;
            while(!solved) {
                auto nx = cx+dx[i];
                auto ny = cy+dy[i];            
                if(nx >= m || nx < 0 || ny >= n || ny < 0 || grids[nx][ny] == 'D') {
                    if(visited[cx][cy] == false) {
                        //cout << cx << ' ' << cy <<endl;
                        visited[cx][cy] = true;
                        cnt++;                        
                        if(grids[cx][cy] =='G') {
                            solved = true;
                            answer = cnt;
                        } else {                            
                            q.push(node(cx,cy,cnt));
                        }
                    }
                    break;
                }     
                cx = nx;
                cy = ny;    
            }
        }
    }
    
    return answer;
}
