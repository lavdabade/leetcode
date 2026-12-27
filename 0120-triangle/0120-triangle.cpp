class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<int> prev(n+1, 0);
        for(int i=n-1; i>=0; i--) {
            vector<int> curr(n+1, 0);
            for(int j=i; j>=0; j--) {
                int down = prev[j];
                int right = prev[j+1];
                curr[j] = triangle[i][j] + min(down, right);
            }
            prev = curr;
        }
        return prev[0];
    }
};

class Solution_Tabulation {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        for(int i=n-1; i>=0; i--) {
            for(int j=i; j>=0; j--) {
                int down = dp[i+1][j];
                int right = dp[i+1][j+1];
                dp[i][j] = triangle[i][j] + min(down, right);
            }
        }
        return dp[0][0];
    }
};

class Solution_Memoisation {
private:
    int minimumTotal(int i, int j, int n, vector<vector<int>> &triangle, vector<vector<int>> &dp) {
        if(i==n) return 0;
        if(dp[i][j] != -1) return dp[i][j];
        int down = minimumTotal(i+1, j, n, triangle, dp);
        int right = minimumTotal(i+1, j+1, n, triangle, dp);
        return dp[i][j] = triangle[i][j] + min(down, right);
    }

public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return minimumTotal(0, 0, n, triangle, dp);
    }
};

class Solution_Recursion {
private:
    int minimumTotal(int i, int j, int n, vector<vector<int>> &triangle) {
        if(i==n) return 0;
        int down = minimumTotal(i+1, j, n, triangle);
        int right = minimumTotal(i+1, j+1, n, triangle);
        return triangle[i][j] + min(down, right);
    }

public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        return minimumTotal(0, 0, n, triangle);
    }
};