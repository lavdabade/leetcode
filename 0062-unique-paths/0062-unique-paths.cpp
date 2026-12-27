class Solution {
private:
    int uniquePaths(int i, int j, int m, int n, vector<vector<int>> &dp) {
        if(i==m || j==n) return 0;
        if(i==m-1 && j==n-1) return 1;
        if(dp[i][j] != -1) return dp[i][j];
        int right = uniquePaths(i, j+1, m, n, dp);
        int down = uniquePaths(i+1, j, m, n, dp);
        return dp[i][j] = right + down;
    }

public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, -1));
        return uniquePaths(0, 0, m, n, dp);
    }
};

class Solution_Recursion {
private:
    int uniquePaths(int i, int j, int m, int n) {
        if(i==m || j==n) return 0;
        if(i==m-1 && j==n-1) return 1;
        int right = uniquePaths(i, j+1, m, n);
        int down = uniquePaths(i+1, j, m, n);
        return right + down;
    }

public:
    int uniquePaths(int m, int n) {
        return uniquePaths(0, 0, m, n);
    }
};