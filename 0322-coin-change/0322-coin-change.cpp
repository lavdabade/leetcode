class Solution {
private:
    int coinChange(int idx, int target, int n, vector<int> &coins, vector<vector<int>> &dp) {
        if(idx == n) {
            if(target == 0) return 0;
            return INT_MAX;
        }
        if(dp[idx][target] != -1) return dp[idx][target];
        int take = INT_MAX;
        if(coins[idx] <= target) {
            int res = coinChange(idx, target-coins[idx], n, coins, dp);
            if(res != INT_MAX) {
                take = 1 + res;
            }
        }
        int notTake = coinChange(idx+1, target, n, coins, dp);
        return dp[idx][target] = min(take, notTake);
    }

public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n, vector<int>(amount+1, -1));
        int ans = coinChange(0, amount, n, coins, dp);
        if(ans == INT_MAX) return -1;
        return ans;
    }
};

class Solution_Recursion {
private:
    int coinChange(int idx, int target, int n, vector<int> &coins) {
        if(idx == n) {
            if(target == 0) return 0;
            return INT_MAX;
        }
        int take = INT_MAX;
        if(coins[idx] <= target) {
            int res = coinChange(idx, target-coins[idx], n, coins);
            if(res != INT_MAX) {
                take = 1 + res;
            }
        }
        int notTake = coinChange(idx+1, target, n, coins);
        return min(take, notTake);
    }

public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        int ans = coinChange(0, amount, n, coins);
        if(ans == INT_MAX) return -1;
        return ans;
    }
};