class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        k*=2;
        int n = prices.size();
        vector<int> prev(k+1, 0);
        for(int idx=n-1; idx>=0; idx--) {
            vector<int> curr(k+1, 0);
            for(int trans=1; trans<=k; trans++) {
                if(trans%2 == 0) {
                    curr[trans] = max(prev[trans], -prices[idx] + prev[trans-1]);
                }
                else {
                    curr[trans] = max(prev[trans], prices[idx] + prev[trans-1]);
                }
            }
            prev = curr;
        }
        return prev[k];
    }
};

class Solution_Tabulation {
public:
    int maxProfit(int k, vector<int>& prices) {
        k*=2;
        int n = prices.size();
        vector<vector<int>> dp(n+1, vector<int>(k+1, 0));
        for(int idx=n-1; idx>=0; idx--) {
            for(int trans=1; trans<=k; trans++) {
                if(trans%2 == 0) {
                    dp[idx][trans] = max(dp[idx+1][trans], -prices[idx] + dp[idx+1][trans-1]);
                }
                else {
                    dp[idx][trans] = max(dp[idx+1][trans], prices[idx] + dp[idx+1][trans-1]);
                }
            }
        }
        return dp[0][k];
    }
};

class Solution_Memoisation {
private:
    int maxProfit(int idx, int trans, int n, vector<int> &price, vector<vector<int>> &dp) {
        if(idx==n || trans==0) return 0;
        if(dp[idx][trans] != -1) return dp[idx][trans];
        if(trans%2 == 0) {
            return dp[idx][trans] = max(maxProfit(idx+1, trans, n, price, dp), -price[idx] + maxProfit(idx+1, trans-1, n, price, dp));
        }
        else {
            return dp[idx][trans] = max(maxProfit(idx+1, trans, n, price, dp), price[idx] + maxProfit(idx+1, trans-1, n, price, dp));
        }
    }

public:
    int maxProfit(int k, vector<int>& prices) {
        k*=2;
        int n = prices.size();
        vector<vector<int>> dp(n, vector<int>(k+1, -1));
        return maxProfit(0, k, n, prices, dp);
    }
};

class Solution_Recursion {
private:
    int maxProfit(int idx, int trans, int n, vector<int> &price) {
        if(idx==n || trans==0) return 0;
        if(trans%2 == 0) {
            return max(maxProfit(idx+1, trans, n, price), -price[idx] + maxProfit(idx+1, trans-1, n, price));
        }
        else {
            return max(maxProfit(idx+1, trans, n, price), price[idx] + maxProfit(idx+1, trans-1, n, price));
        }
    }

public:
    int maxProfit(int k, vector<int>& prices) {
        k*=2;
        int n = prices.size();
        return maxProfit(0, k, n, prices);
    }
};