class Solution {
private:
    bool isBipartite(int node, int parent, vector<int> &mark, vector<vector<int>> &graph) {
        mark[node] = (parent == -1 ? 0 : 1 - mark[parent]);
        for(auto it: graph[node]) {
            if(mark[it] == -1) {
                if(!isBipartite(it, node, mark, graph)) return false;
            }
            else if(parent != -1) {
                if(mark[node] == mark[it]) return false;
            }
        }
        return true;
    }

public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> mark(n, -1);
        for(int i=0; i<n; i++) {
            if(mark[i] == -1) {
                if(!isBipartite(i, -1, mark, graph)) return false;
            }
        }
        return true;
    }
};