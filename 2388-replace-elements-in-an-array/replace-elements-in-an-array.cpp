class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        unordered_map<int, int> mp;
        mp.reserve(nums.size());

        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (auto& op : operations) {
            int idx = mp[op[0]];

            mp.erase(op[0]);
            mp[op[1]] = idx;

            nums[idx] = op[1];
        }

        return nums;
    }
};