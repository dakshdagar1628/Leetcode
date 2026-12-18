
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll eval(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        
        int n = nums.size();
        const ll INF = LLONG_MAX / 4;

        vector<ll> P(n + 1, 0), Q(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            Q[i + 1] = Q[i] + cost[i];
        }

        vector<ll> prev(n + 1, INF), curr(n + 1, INF);

        prev[0] = 0;
        ll ans = INF;

        for (int j = 1; j <= n; j++) {
            deque<Line> dq;

            fill(curr.begin(), curr.end(), INF);

            for (int r = j; r <= n; r++) {

                int p = r - 1;

                // Insert previous DP state
                if (prev[p] != INF) {
                    Line nw = {-Q[p], prev[p]};

                    while (dq.size() >= 2 &&
                           bad(dq[dq.size()-2],
                               dq.back(), nw)) {
                        dq.pop_back();
                    }

                    dq.push_back(nw);
                }

                // Query
                ll x = P[r] + 1LL * k * j;

                while (dq.size() >= 2 &&
                       dq[0].eval(x) >= dq[1].eval(x)) {
                    dq.pop_front();
                }

                curr[r] = x * Q[r] + dq.front().eval(x);
            }

            ans = min(ans, curr[n]);
            prev.swap(curr);
        }

        return ans;
    }
};
