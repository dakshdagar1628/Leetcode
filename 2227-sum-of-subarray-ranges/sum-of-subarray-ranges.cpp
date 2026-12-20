
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;
        vector<int> st;

        // Contribution as maximum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] <= nums[i])) {
                int j = st.back();
                st.pop_back();

                int l = st.empty() ? -1 : st.back();
                int r = i;

                ans += 1LL * nums[j] * (j - l) * (r - j);
            }
            st.push_back(i);
        }

        st.clear();

        // Contribution as minimum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] >= nums[i])) {
                int j = st.back();
                st.pop_back();

                int l = st.empty() ? -1 : st.back();
                int r = i;

                ans -= 1LL * nums[j] * (j - l) * (r - j);
            }
            st.push_back(i);
        }

        return ans;
    }
};
