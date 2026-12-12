#include<bits/stdc++.h>

using namespace std;

int solution(vector<vector<int>> routes) {
    int answer = 1;
    sort(routes.begin(), routes.end());
    int ax = routes[0][0];
    int ay = routes[0][1];
    int cx = routes[0][0];
    int cy = routes[0][1];
    for(int i = 1; i <routes.size(); i++) {
        int x = routes[i][0];
        int y = routes[i][1];        

        if(cy < x) {
            answer++;
            cy = y;
        } else {           
            if(cy > y) cy = y;
        }
        cx = x;
        //cout << "cx:" << cx << ", cy:"<<cy<<endl;
        
        ax = x;
        ay = y > ay ? y : ay;
    }
    
    return answer;
}
