class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int> indegree) {
        queue<int> q;
        for (int i = 0; i < numNodes; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {};
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        vector<int> effGroup = group;
        int nextGroupId = m;
        for (int i = 0; i < n; i++) {
            if (effGroup[i] == -1) {
                effGroup[i] = nextGroupId++;
            }
        }

        int totalGroups = nextGroupId;
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);
        vector<int> lastGroupSeen(totalGroups, -1);

        for (int curr = 0; curr < n; curr++) {
            int gCurr = effGroup[curr];
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev must come before curr
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency: if from different groups, add edge gPrev -> gCurr once per gCurr
                int gPrev = effGroup[prev];
                if (gPrev != gCurr && lastGroupSeen[gPrev] != gCurr) {
                    groupAdj[gPrev].push_back(gCurr);
                    groupIndegree[gCurr]++;
                    lastGroupSeen[gPrev] = gCurr;
                }
            }
        }

        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupIndegree);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);
        if (itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> itemsInGroup(totalGroups);
        for (int item : itemOrder) {
            itemsInGroup[effGroup[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};