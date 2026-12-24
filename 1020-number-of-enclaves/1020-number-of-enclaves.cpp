class Solution {
private:
    void visit(int cx, int cy, int n, int m, int dx[], int dy[], vector<vector<int>> &grid) {
        grid[cx][cy] = 0;
        for(int i=0; i<4; i++) {
            int nx = cx + dx[i];
            int ny = cy + dy[i];
            if(nx>=0 && nx<n && ny>=0 && ny<m && grid[nx][ny]) {
                visit(nx, ny, n, m, dx, dy, grid);
            }
        }
    }

public:
    int numEnclaves(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int dx[] = {0, 1, 0, -1};
        int dy[] = {1, 0, -1, 0};
        for(int i=0; i<n; i++) {
            if(grid[i][0]) visit(i, 0, n, m, dx, dy, grid);
            if(grid[i][m-1]) visit(i, m-1, n, m, dx, dy, grid);
        }
        for(int j=0; j<m; j++) {
            if(grid[0][j]) visit(0, j, n, m, dx, dy, grid);
            if(grid[n-1][j]) visit(n-1, j, n, m, dx, dy, grid);
        }
        int ans = 0;
        for(auto it: grid) {
            for(auto itt: it) {
                if(itt) {
                    ans++;
                }
            }
        }
        return ans;
    }
};