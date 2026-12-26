class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();
        vector<int> prev(n2+1, 0);
        for(int idx1=n1-1; idx1>=0; idx1--) {
            vector<int> curr(n2+1, 0);
            for(int idx2=n2-1; idx2>=0; idx2--) {
                if(text1[idx1] == text2[idx2]) curr[idx2] = 1 + prev[idx2+1];
                else curr[idx2] = max(prev[idx2], curr[idx2+1]);
            }
            prev = curr;
        }
        return prev[0];
    }
};

class Solution_Tabulation {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();
        vector<vector<int>> dp(n1+1, vector<int>(n2+1, 0));
        for(int idx1=n1-1; idx1>=0; idx1--) {
            for(int idx2=n2-1; idx2>=0; idx2--) {
                if(text1[idx1] == text2[idx2]) dp[idx1][idx2] = 1 + dp[idx1+1][idx2+1];
                else dp[idx1][idx2] = max(dp[idx1+1][idx2], dp[idx1][idx2+1]);
            }
        }
        return dp[0][0];
    }
};

class Solution_Memoisation {
private:
    int longestCommonSubsequence(int idx1, int idx2, int n1, int n2, string &text1, string &text2, vector<vector<int>> &dp) {
        if(idx1==n1 || idx2==n2) return 0;
        if(dp[idx1][idx2] != -1) return dp[idx1][idx2];
        if(text1[idx1] == text2[idx2]) return dp[idx1][idx2] = 1 + longestCommonSubsequence(idx1+1, idx2+1, n1, n2, text1, text2, dp);
        else return dp[idx1][idx2] = max(longestCommonSubsequence(idx1+1, idx2, n1, n2, text1, text2, dp), longestCommonSubsequence(idx1, idx2+1, n1, n2, text1, text2, dp));
    }

public:
    int longestCommonSubsequence(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();
        vector<vector<int>> dp(n1, vector<int>(n2, -1));
        return longestCommonSubsequence(0, 0, n1, n2, text1, text2, dp);
    }
};

class Solution_Recursion {
private:
    int longestCommonSubsequence(int idx1, int idx2, int n1, int n2, string &text1, string &text2) {
        if(idx1==n1 || idx2==n2) return 0;
        if(text1[idx1] == text2[idx2]) return 1 + longestCommonSubsequence(idx1+1, idx2+1, n1, n2, text1, text2);
        else return max(longestCommonSubsequence(idx1+1, idx2, n1, n2, text1, text2), longestCommonSubsequence(idx1, idx2+1, n1, n2, text1, text2));
    }

public:
    int longestCommonSubsequence(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();
        return longestCommonSubsequence(0, 0, n1, n2, text1, text2);
    }
};