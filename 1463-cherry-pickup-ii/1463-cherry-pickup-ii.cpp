class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> prev(m, vector<int>(m, 0));
        for(int i=n-1; i>=0; i--) {
            vector<vector<int>> curr(m, vector<int>(m, 0));
            for(int j1=m-1; j1>=0; j1--) {
                for(int j2=0; j2<=m-1; j2++) {
                    int currEle = 0;
                    if(j1 == j2) currEle = grid[i][j1];
                    else currEle = grid[i][j1] + grid[i][j2];
                    int ans = 0;
                    for(int _j1=j1-1; _j1<=j1+1; _j1++) {
                        for(int _j2=j2-1; _j2<=j2+1; _j2++) {
                            if(_j1<0 || _j1==m || _j2<0 || _j2==m) continue;
                            ans = max(ans, prev[_j1][_j2]);
                        }
                    }
                    curr[j1][j2] = currEle + ans;
                }
            }
            prev = curr;
        }
        return prev[0][m-1];
    }
};

class Solution_Tabulation {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<vector<int>>> dp(n+1, vector<vector<int>>(m, vector<int>(m, 0)));
        for(int i=n-1; i>=0; i--) {
            for(int j1=m-1; j1>=0; j1--) {
                for(int j2=0; j2<=m-1; j2++) {
                    int curr = 0;
                    if(j1 == j2) curr = grid[i][j1];
                    else curr = grid[i][j1] + grid[i][j2];
                    int ans = 0;
                    for(int _j1=j1-1; _j1<=j1+1; _j1++) {
                        for(int _j2=j2-1; _j2<=j2+1; _j2++) {
                            if(_j1<0 || _j1==m || _j2<0 || _j2==m) continue;
                            ans = max(ans, dp[i+1][_j1][_j2]);
                        }
                    }
                    dp[i][j1][j2] = curr + ans;
                }
            }
        }
        return dp[0][0][m-1];
    }
};

class Solution_Memoisation {
private:
    int cherryPickup(int i, int j1, int j2, int n, int m, vector<vector<int>> &grid, vector<vector<vector<int>>> &dp) {
        if(i == n) return 0;
        if(dp[i][j1][j2] != -1) return dp[i][j1][j2];
        int curr = 0;
        if(j1 == j2) curr = grid[i][j1];
        else curr = grid[i][j1] + grid[i][j2];
        int ans = 0;
        for(int _j1=j1-1; _j1<=j1+1; _j1++) {
            for(int _j2=j2-1; _j2<=j2+1; _j2++) {
                if(_j1<0 || _j1==m || _j2<0 || _j2==m) continue;
                ans = max(ans, cherryPickup(i+1, _j1, _j2, n, m, grid, dp));
            }
        }
        return dp[i][j1][j2] = curr + ans;
    }

public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(m, -1)));
        return cherryPickup(0, 0, m-1, n, m, grid, dp);
    }
};

class Solution_Recursion {
private:
    int cherryPickup(int i, int j1, int j2, int n, int m, vector<vector<int>> &grid) {
        if(i == n) return 0;
        int curr = 0;
        if(j1 == j2) curr = grid[i][j1];
        else curr = grid[i][j1] + grid[i][j2];
        int ans = 0;
        for(int _j1=j1-1; _j1<=j1+1; _j1++) {
            for(int _j2=j2-1; _j2<=j2+1; _j2++) {
                if(_j1<0 || _j1==m || _j2<0 || _j2==m) continue;
                ans = max(ans, cherryPickup(i+1, _j1, _j2, n, m, grid));
            }
        }
        return curr + ans;
    }

public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        return cherryPickup(0, 0, m-1, n, m, grid);
    }
};