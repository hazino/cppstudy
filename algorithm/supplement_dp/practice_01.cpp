#include <iostream>
#include <vector>
#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
int solution(vector<vector<int> > land)
{
    int answer = 0;
    int sz = land.size(); 
    int max_v,max_i,sec_v,sec_i;
    vector<pii> vec{{land[0][0],0}, {land[0][1],1}, {land[0][2],2}, {land[0][3],3}};
    sort(vec.begin(), vec.end(), greater<>()); 
    max_v = vec[0].first;
    max_i = vec[0].second;
    sec_v = vec[1].first;
    sec_i = vec[1].second;
    answer = max_v;
    vec.clear();
    for(int i = 0; i < sz; i++) {           
        if(i == 0) continue;       
        for(int j = 0; j < 4; j++) {
            if(j == max_i) land[i][j] += sec_v;
            else land[i][j] += max_v;
            vec.push_back({land[i][j],j});
        }
        sort(vec.begin(), vec.end(), greater<>()); 
        max_v = vec[0].first;
        max_i = vec[0].second;
        sec_v = vec[1].first;
        sec_i = vec[1].second;
        answer = max_v;
        vec.clear();
    }
    return answer;
}
