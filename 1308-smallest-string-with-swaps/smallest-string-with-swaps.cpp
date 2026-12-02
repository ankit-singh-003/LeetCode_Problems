class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
            return;

        if (sz[rootX] < sz[rootY])
            swap(rootX, rootY);

        parent[rootY] = rootX;
        sz[rootX] += sz[rootY];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Connect indices that can be swapped
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group characters by connected component
        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 3: Sort characters within each component
        for (int i = 0; i < n; i++) {
            if (groups[i].empty())
                continue;

            string chars = "";

            for (int index : groups[i]) {
                chars += s[index];
            }

            sort(chars.begin(), chars.end());

            // Step 4: Place sorted characters back
            for (int j = 0; j < groups[i].size(); j++) {
                s[groups[i][j]] = chars[j];
            }
        }

        return s;
    }
};