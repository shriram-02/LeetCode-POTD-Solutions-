class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>> accounts) {
        int n = accounts.size();

        vector<int> parent(n), rank(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        auto unite = [&](int a, int b) {
            int pa = find(a);
            int pb = find(b);

            if (pa != pb) {
                if (rank[pa] < rank[pb])
                    swap(pa, pb);

                parent[pb] = pa;

                if (rank[pa] == rank[pb])
                    rank[pa]++;
            }
        };

        unordered_map<string, int> mp;

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];

                if (mp.find(email) != mp.end())
                    unite(i, mp[email]);
                else
                    mp[email] = i;
            }
        }

        unordered_map<int, set<string>> merged;

        for (auto &it : mp) {
            int root = find(it.second);
            merged[root].insert(it.first);
        }

        vector<vector<string>> ans;

        for (auto &it : merged) {
            vector<string> temp;
            temp.push_back(accounts[it.first][0]);

            for (auto &email : it.second)
                temp.push_back(email);

            ans.push_back(temp);
        }

        return ans;
    }
};