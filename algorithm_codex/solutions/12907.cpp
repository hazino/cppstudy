#include <bits/stdc++.h>
using namespace std;

int solution(int n, vector<int> money) {
    const int MOD = 1'000'000'007;

    vector<long long> dp(n + 1, 0);
    dp[0] = 1;

    for (int coin : money) {
        for (int amount = coin; amount <= n; amount++) {
            dp[amount] += dp[amount - coin];
            dp[amount] %= MOD;
        }
    }

    return static_cast<int>(dp[n]);
}
