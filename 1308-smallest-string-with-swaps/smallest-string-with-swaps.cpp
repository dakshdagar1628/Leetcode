
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        // Build connected components
        for (auto &p : pairs)
            unite(p[0], p[1]);

        // Group characters by component
        unordered_map<int, vector<char>> groups;

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(s[i]);

        // Sort each component's characters
        for (auto &it : groups)
            sort(it.second.rbegin(), it.second.rend());

        // Place smallest available character at each index
        for (int i = 0; i < n; i++) {
            auto &v = groups[find(i)];
            s[i] = v.back();
            v.pop_back();
        }

        return s;
    }
};
