class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int n = adj.size();

        if (n == 1) return {0};

        vector<int> degree(n);
        queue<int> q;

        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1)
                q.push(i);
        }

        int remaining = n;

        while (remaining > 2) {
            int sz = q.size();
            remaining -= sz;

            while (sz--) {
                int node = q.front();
                q.pop();

                for (int nei : adj[node]) {
                    degree[nei]--;

                    if (degree[nei] == 1)
                        q.push(nei);
                }
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }

        return ans;
    }
};