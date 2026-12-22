
class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};

        for (char c : s)
            freq[c - 'a']++;

        int bucket[17] = {0};
        int distinct = 0;

        for (int f : freq) {
            if (f > 0) {
                bucket[f]++;
                distinct++;
            }
        }

        int need = distinct - k;
        int ans = 0;

        for (int i = 1; i <= 16 && need > 0; i++) {
            int take = min(need, bucket[i]);
            ans += take * i;
            need -= take;
        }

        return ans;
    }
};
