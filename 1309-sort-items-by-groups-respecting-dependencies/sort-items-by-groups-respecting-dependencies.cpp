class Solution {
public:
    vector<int> topologicalSort(
        vector<vector<int>>& graph,
        vector<int>& indegree
    ) {
        queue<int> q;
        vector<int> result;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            result.push_back(node);

            for (int next : graph[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (result.size() != graph.size()) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        // Assign a unique group to every ungrouped item.
        int totalGroups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Graphs for group-level and item-level dependencies.
        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {

                // Dependency within the same group.
                if (group[i] == group[before]) {
                    itemGraph[before].push_back(i);
                    itemIndegree[i]++;
                }

                // Dependency between different groups.
                else {
                    groupGraph[group[before]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 1: Topologically sort groups.
        vector<int> sortedGroups =
            topologicalSort(groupGraph, groupIndegree);

        if (sortedGroups.empty()) {
            return {};
        }

        // Step 2: Topologically sort items.
        vector<int> sortedItems =
            topologicalSort(itemGraph, itemIndegree);

        if (sortedItems.empty()) {
            return {};
        }

        // Store sorted items according to their groups.
        vector<vector<int>> itemsByGroup(totalGroups);

        for (int item : sortedItems) {
            itemsByGroup[group[item]].push_back(item);
        }

        // Step 3: Construct the final answer.
        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : itemsByGroup[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};