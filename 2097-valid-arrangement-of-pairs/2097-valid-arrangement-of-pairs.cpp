class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int m = static_cast<int>(pairs.size());
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;
        adj.reserve(m);
        outDeg.reserve(m);
        inDeg.reserve(m);

        for (const auto& p : pairs) {
            int u = p[0];
            int v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        // Start at the unique node with outDeg - inDeg == 1, or any node if Eulerian circuit
        int start = pairs[0][0];
        for (const auto& [node, out] : outDeg) {
            if (out - inDeg[node] == 1) {
                start = node;
                break;
            }
        }

        // Iterative Hierholzer's algorithm
        vector<int> st = {start};
        vector<int> path;
        path.reserve(m + 1);

        while (!st.empty()) {
            int u = st.back();
            auto& neighbors = adj[u];
            if (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(m);
        for (int i = 0; i < m; i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};