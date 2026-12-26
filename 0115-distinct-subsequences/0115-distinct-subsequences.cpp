class Solution {
private:
    int numDistinct(int i, int j, int n, int m, string &s, string &t, vector<vector<int>> &dp) {
        if(j == m) return 1;
        if(i == n) return 0;
        if(dp[i][j] != -1) return dp[i][j];
        if(s[i] == t[j]) return dp[i][j] = numDistinct(i+1, j+1, n, m, s, t, dp) + numDistinct(i+1, j, n, m, s, t, dp);
        return dp[i][j] = numDistinct(i+1, j, n, m, s, t, dp);
    }

public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return numDistinct(0, 0, n, m, s, t, dp);
    }
};

class Solution_Recursion {
private:
    int numDistinct(int i, int j, int n, int m, string &s, string &t) {
        if(j == m) return 1;
        if(i == n) return 0;
        if(s[i] == t[j]) return numDistinct(i+1, j+1, n, m, s, t) + numDistinct(i+1, j, n, m, s, t);
        return numDistinct(i+1, j, n, m, s, t);
    }

public:
    int numDistinct(string s, string t) {
        int n = s.size();
        int m = t.size();
        return numDistinct(0, 0, n, m, s, t);
    }
};