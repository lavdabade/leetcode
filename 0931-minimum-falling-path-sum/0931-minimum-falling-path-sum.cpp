class Solution {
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