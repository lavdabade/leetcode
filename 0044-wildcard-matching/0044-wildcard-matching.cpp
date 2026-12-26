class Solution {
private:
    bool isAllStars(int idx, int n, string &s) {
        while(idx < n) {
            if(s[idx] != '*') return false;
            idx++;
        }
        return true;
    }

public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        vector<int> prev(m+1, 0);
        for(int j=0; j<=m; j++) prev[j] = isAllStars(j, m, p);
        for(int i=n-1; i>=0; i--) {
            vector<int> curr(m+1, 0);
            for(int j=m-1; j>=0; j--) {
                if(s[i] == p[j] || p[j] == '?') curr[j] = prev[j+1];
                else if(p[j] == '*') curr[j] = (prev[j] || curr[j+1]);
                else curr[j] = false; 
            }
            prev = curr;
        }
        return prev[0];
    }
};

class Solution_Tabulation {
private:
    bool isAllStars(int idx, int n, string &s) {
        while(idx < n) {
            if(s[idx] != '*') return false;
            idx++;
        }
        return true;
    }

public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        for(int j=0; j<=m; j++) dp[n][j] = isAllStars(j, m, p);
        for(int i=n-1; i>=0; i--) {
            for(int j=m-1; j>=0; j--) {
                if(s[i] == p[j] || p[j] == '?') dp[i][j] = dp[i+1][j+1];
                else if(p[j] == '*') dp[i][j] = (dp[i+1][j] || dp[i][j+1]);
                else dp[i][j] = false; 
            }
        }
        return dp[0][0];
    }
};

class Solution_Memoisation {
private:
    bool isAllStars(int idx, int n, string &s) {
        while(idx < n) {
            if(s[idx] != '*') return false;
            idx++;
        }
        return true;
    }

    bool isMatch(int i, int j, int n, int m, string &s, string &p, vector<vector<int>> &dp) {
        if(i == n) return isAllStars(j, m, p);
        if(j == m) return false;
        if(dp[i][j] != -1) return dp[i][j];
        if(s[i] == p[j] || p[j] == '?') return dp[i][j] = isMatch(i+1, j+1, n, m, s, p, dp);
        if(p[j] == '*') return dp[i][j] = (isMatch(i+1, j, n, m, s, p, dp) || isMatch(i, j+1, n, m, s, p, dp));
        return dp[i][j] = false; 
    }

public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return isMatch(0, 0, n, m, s, p, dp);
    }
};

class Solution_Recursion {
private:
    bool isAllStars(int idx, int n, string &s) {
        while(idx < n) {
            if(s[idx] != '*') return false;
            idx++;
        }
        return true;
    }

    bool isMatch(int i, int j, int n, int m, string &s, string &p) {
        if(i == n) return isAllStars(j, m, p);
        if(j == m) return false;
        if(s[i] == p[j] || p[j] == '?') return isMatch(i+1, j+1, n, m, s, p);
        if(p[j] == '*') return (isMatch(i+1, j, n, m, s, p) || isMatch(i, j+1, n, m, s, p));
        return false; 
    }

public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        return isMatch(0, 0, n, m, s, p);
    }
};