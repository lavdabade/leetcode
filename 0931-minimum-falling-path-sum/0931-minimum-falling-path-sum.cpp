class Solution {
private:
    void minFallingPathSum(int n, int m, vector<vector<int>> &matrix, vector<int> &prev) {
        for(int i=n-1; i>=0; i--) {
            vector<int> curr(m, 0);
            for(int j=m-1; j>=0; j--) {
                int down = prev[j];
                int left = INT_MAX;
                if(j!=0) {
                    left = prev[j-1];
                }
                int right = INT_MAX;
                if(j!=m-1) {
                    right = prev[j+1];
                }
                curr[j] = matrix[i][j] + min(down, min(left, right));
            }
            prev = curr;
        }
    }

public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int ans = INT_MAX;
        int n = matrix.size();
        int m = matrix[0].size();
        vector<int> prev(m, 0);
        minFallingPathSum(n, m, matrix, prev);
        for(int j=0; j<m; j++) {
            ans = min(ans, prev[j]);
        }
        return ans;
    }
};

class Solution_Tabulation {
private:
    void minFallingPathSum(int n, int m, vector<vector<int>> &matrix, vector<vector<int>> &dp) {
        for(int i=n-1; i>=0; i--) {
            for(int j=m-1; j>=0; j--) {
                int down = dp[i+1][j];
                int left = INT_MAX;
                if(j!=0) {
                    left = dp[i+1][j-1];
                }
                int right = INT_MAX;
                if(j!=m-1) {
                    right = dp[i+1][j+1];
                }
                dp[i][j] = matrix[i][j] + min(down, min(left, right));
            }
        }
    }

public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int ans = INT_MAX;
        int n = matrix.size();
        int m = matrix[0].size();
        vector<vector<int>> dp(n+1, vector<int>(m, 0));
        minFallingPathSum(n, m, matrix, dp);
        for(int j=0; j<m; j++) {
            ans = min(ans, dp[0][j]);
        }
        return ans;
    }
};

class Solution_Memoisation {
private:
    int minFallingPathSum(int i, int j, int n, int m, vector<vector<int>> &matrix, vector<vector<int>> &dp) {
        if(i==n) return 0;
        if(dp[i][j] != -1) return dp[i][j];
        int down = minFallingPathSum(i+1, j, n, m, matrix, dp);
        int left = INT_MAX;
        if(j!=0) {
            left = minFallingPathSum(i+1, j-1, n, m, matrix, dp);
        }
        int right = INT_MAX;
        if(j!=m-1) {
            right = minFallingPathSum(i+1, j+1, n, m, matrix, dp);
        }
        return dp[i][j] = matrix[i][j] + min(left, min(down, right));
    }

public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int ans = INT_MAX;
        int n = matrix.size();
        int m = matrix[0].size();
        vector<vector<int>> dp(n+1, vector<int>(m, -1));
        for(int j=0; j<m; j++) {
            ans = min(ans, minFallingPathSum(0, j, n, m, matrix, dp));
        }
        return ans;
    }
};

class Solution_Recursion {
private:
    int minFallingPathSum(int i, int j, int n, int m, vector<vector<int>> &matrix) {
        if(i==n) return 0;
        int down = minFallingPathSum(i+1, j, n, m, matrix);
        int left = INT_MAX;
        if(j!=0) {
            left = minFallingPathSum(i+1, j-1, n, m, matrix);
        }
        int right = INT_MAX;
        if(j!=m-1) {
            right = minFallingPathSum(i+1, j+1, n, m, matrix);
        }
        return matrix[i][j] + min(left, min(down, right));
    }

public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int ans = INT_MAX;
        int n = matrix.size();
        int m = matrix[0].size();
        for(int j=0; j<m; j++) {
            ans = min(ans, minFallingPathSum(0, j, n, m, matrix));
        }
        return ans;
    }
};