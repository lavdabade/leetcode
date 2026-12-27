class Solution {
private:
    int change(int idx, int target, int n, vector<int> &coins, vector<vector<int>> &dp) {
        if(idx == n) {
            if(target == 0) return 1;
            return 0;
        }
        if(dp[idx][target] != -1) return dp[idx][target];
        int take = 0;
        if(coins[idx] <= target) {
            take = change(idx, target-coins[idx], n, coins, dp);
        }
        int notTake = change(idx+1, target, n, coins, dp);
        return dp[idx][target] = take + notTake;
    }

public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount+1, -1));
        return change(0, amount, n, coins, dp);
    }
};

class Solution_Recursion {
private:
    int change(int idx, int target, int n, vector<int> &coins) {
        if(idx == n) {
            if(target == 0) return 1;
            return 0;
        }
        int take = 0;
        if(coins[idx] <= target) {
            take = change(idx, target-coins[idx], n, coins);
        }
        int notTake = change(idx+1, target, n, coins);
        return take + notTake;
    }

public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        return change(0, amount, n, coins);
    }
};