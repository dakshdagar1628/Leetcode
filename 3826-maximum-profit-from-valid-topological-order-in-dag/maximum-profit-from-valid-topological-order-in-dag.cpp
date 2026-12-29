class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        vector<int> pre(n, 0);

        for (auto& e : edges)
            pre[e[1]] |= (1 << e[0]);

        int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount(mask) + 1;
            int rem = full ^ mask;

            while (rem) {
                int bit = rem & -rem;
                rem ^= bit;

                int i = __builtin_ctz(bit);

                if ((mask & pre[i]) == pre[i]) {
                    int next = mask | bit;
                    dp[next] = max(dp[next],
                                   dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[full];
    }
};