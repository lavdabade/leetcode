class Solution {
private:
    int minDistance(int i1, int i2, int n1, int n2, string &word1, string &word2, vector<vector<int>> &dp) {
        if(i1 == n1) return n2 - i2;
        if(i2 == n2) return n1 - i1;
        if(dp[i1][i2] != -1) return dp[i1][i2];
        if(word1[i1] == word2[i2]) return dp[i1][i2] = minDistance(i1+1, i2+1, n1, n2, word1, word2, dp);
        else return dp[i1][i2] = 1 + min(minDistance(i1+1, i2+1, n1, n2, word1, word2, dp), 
                                         min(minDistance(i1+1, i2, n1, n2, word1, word2, dp),
                                             minDistance(i1, i2+1, n1, n2, word1, word2, dp))
                    );
    }

public:
    int minDistance(string word1, string word2) {
        int n1 = word1.size();
        int n2 = word2.size();
        vector<vector<int>> dp(n1, vector<int>(n2, -1));
        return minDistance(0, 0, n1, n2, word1, word2, dp);
    }
};

class Solution_Recursion {
private:
    int minDistance(int i1, int i2, int n1, int n2, string &word1, string &word2) {
        if(i1 == n1) return n2 - i2;
        if(i2 == n2) return n1 - i1;
        if(word1[i1] == word2[i2]) return minDistance(i1+1, i2+1, n1, n2, word1, word2);
        else return 1 + min(minDistance(i1+1, i2+1, n1, n2, word1, word2), 
                            min(minDistance(i1+1, i2, n1, n2, word1, word2),
                                minDistance(i1, i2+1, n1, n2, word1, word2))
                    );
    }

public:
    int minDistance(string word1, string word2) {
        int n1 = word1.size();
        int n2 = word2.size();
        return minDistance(0, 0, n1, n2, word1, word2);
    }
};