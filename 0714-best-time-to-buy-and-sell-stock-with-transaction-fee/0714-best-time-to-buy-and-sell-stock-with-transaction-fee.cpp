class Solution {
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