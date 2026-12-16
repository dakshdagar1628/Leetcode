class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int ans = 1;

        int original = 1;        // Unchanged run ending at i - 1
        int originalBefore = 0;  // Unchanged run ending at i - 2
        int bestFixed = 1;       // Best run ending at i - 1, keeping that value

        for (int i = 1; i < n; ++i) {
            int nextOriginal = 1;
            int nextFixed = 2;  // Replace nums[i - 1] to start a new pair.

            if (nums[i - 1] <= nums[i]) {
                nextOriginal = original + 1;
                nextFixed = max(nextFixed, bestFixed + 1);
            }

            // Replace nums[i - 1] to join the unchanged run ending at i - 2.
            if (i >= 2 && nums[i - 2] <= nums[i]) {
                nextFixed = max(nextFixed, originalBefore + 2);
            }

            // Replacing nums[i] itself can extend the previous unchanged run.
            ans = max(ans, max(nextFixed, original + 1));

            originalBefore = original;
            original = nextOriginal;
            bestFixed = nextFixed;
        }

        return ans;
    }
};