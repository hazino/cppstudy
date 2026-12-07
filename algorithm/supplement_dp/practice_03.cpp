#include <bits/stdc++.h>
using namespace std;
int solution(int m, int n, vector<vector<int>> puddles) {
    const int MOD = 1'000'000'007;
    // 함수 호출마다 초기화
    vector<vector<bool>> waters(n, vector<bool>(m, false));
    vector<vector<long long>> dp(n, vector<long long>(m, 0));
    for (const auto& p : puddles) {
        waters[p[1] - 1][p[0] - 1] = true;
    }
    dp[0][0] = 1;  // 시작점에 있는 방법은 1가지

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < m; col++) {
            if (waters[row][col]) continue;
            if (row == 0 && col == 0) continue;
            if (row > 0) {
                dp[row][col] += dp[row - 1][col];
            }
            if (col > 0) {
                dp[row][col] += dp[row][col - 1];
            }
            dp[row][col] %= MOD;
        }
    }
    return dp[n - 1][m - 1];
}
