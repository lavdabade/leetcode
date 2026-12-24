class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int coolDown = 1;
        int n = prices.size();
        vector<vector<int>> dp(n+1, vector<int>(2, 0));
        for(int idx=n-1; idx>=0; idx--) {
            for(int canBuy=0; canBuy<=1; canBuy++) {
                if(canBuy == 1) {
                    int notBuy = dp[idx+1][canBuy];
                    int buy = -prices[idx];
                    if(idx+coolDown < n) buy += dp[idx+1][1-canBuy];
                    dp[idx][canBuy] = max(notBuy, buy);
                }
                else {
                    int notSell = dp[idx+1][canBuy];
                    int sell = prices[idx];
                    if(idx+coolDown < n) sell += dp[idx+coolDown+1][1-canBuy];
                    dp[idx][canBuy] = max(notSell, sell);
                }
            }
        }
        return dp[0][1];
    }
};

class Solution_Memoisation {
int maxProfit(int idx, int canBuy, int coolDown, int n, vector<int> &prices, vector<vector<int>> &dp) {
    if(idx == n) return 0;
    if(dp[idx][canBuy] != -1) return dp[idx][canBuy];
    if(canBuy == 1) {
        int notBuy = maxProfit(idx+1, canBuy, coolDown, n, prices, dp);
        int buy = -prices[idx];
        if(idx+coolDown < n) buy += maxProfit(idx+1, 1-canBuy, coolDown, n, prices, dp);
        return dp[idx][canBuy] = max(notBuy, buy);
    }
    else {
        int notSell = maxProfit(idx+1, canBuy, coolDown, n, prices, dp);
        int sell = prices[idx];
        if(idx+coolDown < n) sell += maxProfit(idx+coolDown+1, 1-canBuy, coolDown, n, prices, dp);
        return dp[idx][canBuy] = max(notSell, sell);
    }
}

public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        vector<vector<int>> dp(n, vector<int>(2, -1));
        return maxProfit(0, 1, 1, n, prices, dp);
    }
};

class Solution_Recursion {
int maxProfit(int idx, int canBuy, int coolDown, int n, vector<int> &prices) {
    if(idx == n) return 0;
    if(canBuy == 1) {
        int notBuy = maxProfit(idx+1, canBuy, coolDown, n, prices);
        int buy = -prices[idx];
        if(idx+coolDown < n) buy += maxProfit(idx+1, 1-canBuy, coolDown, n, prices);
        return max(notBuy, buy);
    }
    else {
        int notSell = maxProfit(idx+1, canBuy, coolDown, n, prices);
        int sell = prices[idx];
        if(idx+coolDown < n) sell += maxProfit(idx+coolDown+1, 1-canBuy, coolDown, n, prices);
        return max(notSell, sell);
    }
}

public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        return maxProfit(0, 1, 1, n, prices);
    }
};