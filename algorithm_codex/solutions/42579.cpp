#include <bits/stdc++.h>
using ll = long long;
const ll ENF = LLONG_MAX / 4;
using namespace std;
struct node {
    int play, index;
    bool operator<(const node& other) const {
        if(play != other.play)
            return play > other.play;
        return index < other.index;
    }
};
map<string, ll> cnt;
unordered_map<string, set<node>> chk;
vector<int> solution(vector<string> genres, vector<int> plays) {
    vector<int> answer;
    for(int i = 0; i < genres.size(); i++){
        int play = plays[i];
        string genre = genres[i];
        cnt[genre] +=play;
        chk[genre].insert({play,i});
    }
    vector<pair<string,ll>> vec;
    for(auto [a,b] : cnt)
        vec.push_back({a,b});
    sort(vec.begin(), vec.end(), [](const pair<string,ll>& a, const pair<string,ll>& b) {
        return a.second > b.second;
    });
    for(auto [genre, play]: vec) {
        int i = 0;
        for(auto n : chk[genre]){
            answer.push_back(n.index);
            if(++i >= 2) break;
        }            
    }       
        
    return answer;
}
