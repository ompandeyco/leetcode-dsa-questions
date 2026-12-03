class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Assign unique group to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort for items
        auto topoSort = [](vector<vector<int>>& graph, vector<int>& indegree, int size) {
            vector<int> order;
            queue<int> q;

            for (int i = 0; i < size; i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                order.push_back(node);

                for (int next : graph[node]) {
                    indegree[next]--;

                    if (indegree[next] == 0) {
                        q.push(next);
                    }
                }
            }

            if (order.size() != size) {
                return vector<int>();
            }

            return order;
        };

        vector<int> itemOrder = topoSort(itemGraph, itemIndegree, n);

        vector<int> groupOrder = topoSort(groupGraph, groupIndegree, m);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // Store sorted items by group
        vector<vector<int>> groupItems(m);

        for (int item : itemOrder) {
            groupItems[group[item]].push_back(item);
        }

        // Build final answer according to group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};