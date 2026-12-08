class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        long long left = 0, right = 0;
        long long mini = LLONG_MAX;

        for (int x : nums)
            right += x;

        for (int i = 0; i < n; i++) {
            left += nums[i];
            right -= nums[i];

            long long a = left / (i + 1);
            long long b = (i == n - 1) ? 0 : right / (n - i - 1);

            long long diff = abs(a - b);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }

            if (mini == 0) return ans;
        }

        return ans;
    }
};