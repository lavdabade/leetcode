class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        vector<int> prev(2, 0);
        for(int idx=n-1; idx>=0; idx--) {
            vector<int> curr(2, 0);
            for(int canBuy=0; canBuy<=1; canBuy++) {
                if(canBuy == 1) {
                    curr[canBuy] = max(prev[canBuy], -prices[idx] + prev[1-canBuy]);
                } 
                else {
                    curr[canBuy] = max(prev[canBuy], prices[idx] - fee + prev[1-canBuy]);
                }
            }
            prev = curr;
        }
        return prev[1];
    }
};

class Solution_Tabulation {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        vector<vector<int>> dp(n+1, vector<int>(2, 0));
        for(int idx=n-1; idx>=0; idx--) {
            for(int canBuy=0; canBuy<=1; canBuy++) {
                if(canBuy == 1) {
                    dp[idx][canBuy] = max(dp[idx+1][canBuy], -prices[idx] + dp[idx+1][1-canBuy]);
                } 
                else {
                    dp[idx][canBuy] = max(dp[idx+1][canBuy], prices[idx] - fee + dp[idx+1][1-canBuy]);
                }
            }
        }
        return dp[0][1];
    }
};

class Solution_Memoisation {
private:
    int maxProfit(int idx, int canBuy, int fee, int n, vector<int> &prices, vector<vector<int>> &dp) {
        if(idx == n) return 0;
        if(dp[idx][canBuy] != -1) return dp[idx][canBuy];
        if(canBuy == 1) {
            return dp[idx][canBuy] = max(maxProfit(idx+1, canBuy, fee, n, prices, dp), -prices[idx] + maxProfit(idx+1, 1-canBuy, fee, n, prices, dp));
        } 
        else {
            return dp[idx][canBuy] = max(maxProfit(idx+1, canBuy, fee, n, prices, dp), prices[idx] - fee + maxProfit(idx+1, 1-canBuy, fee, n, prices, dp));
        }
    }

public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        vector<vector<int>> dp(n, vector<int>(2, -1));
        return maxProfit(0, 1, fee, n, prices, dp);
    }
};

class Solution_Recursion {
private:
    int maxProfit(int idx, int canBuy, int fee, int n, vector<int> &prices) {
        if(idx == n) return 0;
        if(canBuy == 1) {
            return max(maxProfit(idx+1, canBuy, fee, n, prices), -prices[idx] + maxProfit(idx+1, 1-canBuy, fee, n, prices));
        } 
        else {
            return max(maxProfit(idx+1, canBuy, fee, n, prices), prices[idx] - fee + maxProfit(idx+1, 1-canBuy, fee, n, prices));
        }
    }

public:
    int maxProfit(vector<int>& prices, int fee) {
        int n = prices.size();
        return maxProfit(0, 1, fee, n, prices);
    }
};