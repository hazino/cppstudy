#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll ENF = LLONG_MAX / 4;
bool pp[105][105] = {false};
ll dp[105][105] = {0};
int solution(int m, int n, vector<vector<int>> puddles) {
    const ll MOD =  1'000'000'007;
    for(auto i : puddles) pp[i[1]-1][i[0]-1] = true;
    
    for(int i = 0 ; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(pp[i][j] == true) continue;     
            if(i == 0 && j == 0) dp[i][j] = 1;
            else if(i == 0) dp[i][j] = dp[i][j-1];
            else if(j == 0) dp[i][j] = dp[i-1][j];
            else dp[i][j] = (dp[i-1][j] + dp[i][j-1]) % MOD;
        }
    }
    return dp[n-1][m-1] % MOD;
}
