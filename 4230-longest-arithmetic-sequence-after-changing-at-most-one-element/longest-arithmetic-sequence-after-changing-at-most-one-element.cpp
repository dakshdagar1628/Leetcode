
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<long long> d(n - 1);

        for (int i = 0; i < n - 1; i++) {
            d[i] = 1LL * nums[i + 1] - nums[i];
        }

        int m = n - 1;

        vector<int> left(m, 1), right(m, 1);

        // Consecutive equal differences ending at i
        for (int i = 1; i < m; i++) {
            if (d[i] == d[i - 1])
                left[i] = left[i - 1] + 1;
        }

        // Consecutive equal differences starting at i
        for (int i = m - 2; i >= 0; i--) {
            if (d[i] == d[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int ans = 2;

        // Case 1: No replacement
        // Case 2: Replacement at either endpoint
        for (int i = 0; i < m; i++) {
            ans = max(ans, left[i] + 1);

            if (left[i] < m)
                ans = max(ans, left[i] + 2);
        }

        // Case 3: Replacement at an interior element
        for (int i = 0; i + 1 < m; i++) {

            long long sum = d[i] + d[i + 1];

            if (sum % 2 != 0)
                continue;

            long long target = sum / 2;

            int L = 0, R = 0;

            if (i > 0 && d[i - 1] == target)
                L = left[i - 1];

            if (i + 2 < m && d[i + 2] == target)
                R = right[i + 2];

            ans = max(ans, L + 2 + R + 1);
        }

        return ans;
    }
};
