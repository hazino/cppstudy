#include <string>
#include <vector>
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<string,ll> chk_gen;

struct SongCompare {
    bool operator()(const pair<ll, int>& a,
                    const pair<ll, int>& b) const {
        if (a.first != b.first) {
            return a.first > b.first;  // 재생 횟수 내림차순
        }
        return a.second < b.second;   // 인덱스 오름차순
    }
};

map<string, set<pair<ll, int>, SongCompare>> playlists;
vector<int> solution(vector<string> genres, vector<int> plays) {
    vector<int> answer;
    int sz = genres.size();
    for(int i = 0; i <sz; i++) {
        chk_gen[genres[i]] += plays[i];
        playlists[genres[i]].insert({plays[i], i});
    }
    vector<pair<string, ll>> chk_genres(
        chk_gen.begin(), chk_gen.end()
    );
    sort(chk_genres.begin(), chk_genres.end(),
         [](const pair<string, ll>& a, const pair<string, ll>& b) {
             return a.second > b.second;
         });
    for(auto n : chk_genres) {
        auto genre = n.first;
        int count = 0;
        for (const auto& [playCount, index] : playlists[genre]) {
            answer.push_back(index);
            if (++count == 2) break;
        }
    }
    return answer;
}
