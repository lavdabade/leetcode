class Solution {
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