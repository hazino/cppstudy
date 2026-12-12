#include <bits/stdc++.h>
using namespace std;

int solution(int N, int number) {
    using ll = long long;

    vector<unordered_set<ll>> dp(9);

    ll repeated = 0;

    for (int count = 1; count <= 8; count++) {
        // N, NN, NNN, ...
        repeated = repeated * 10 + N;
        dp[count].insert(repeated);

        // 사용 횟수를 두 부분으로 나누기
        for (int left = 1; left < count; left++) {
            int right = count - left;

            for (ll a : dp[left]) {
                for (ll b : dp[right]) {
                    dp[count].insert(a + b);
                    dp[count].insert(a - b);
                    dp[count].insert(a * b);

                    if (b != 0) {
                        dp[count].insert(a / b);
                    }
                }
            }
        }

        // 적은 횟수부터 확인하므로 처음 찾은 것이 최솟값
        if (dp[count].count(number) > 0) {
            return count;
        }
    }
    return -1;
}
