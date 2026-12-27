class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<int>> dp(n+1, vector<int>(amount+1, INT_MAX));
        dp[n][0] = 0;
        for(int idx=n-1; idx>=0; idx--) {
            for(int target=0; target<=amount; target++) {
                int take = INT_MAX;
                if(coins[idx] <= target) {
                    int res = dp[idx][target-coins[idx]];
                    if(res != INT_MAX) {
                        take = 1 + res;
                    }
                }
                int notTake = dp[idx+1][target];
                dp[idx][target] = min(take, notTake);
            }
        }
        if(dp[0][amount] == INT_MAX) return -1;
        return dp[0][amount];
    }
};

class Solution_Tabulation {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<int> prev(amount+1, INT_MAX);
        prev[0] = 0;
        for(int idx=n-1; idx>=0; idx--) {
            vector<int> curr(amount+1, INT_MAX);
            for(int target=0; target<=amount; target++) {
                int take = INT_MAX;
                if(coins[idx] <= target) {
                    int res = curr[target-coins[idx]];
                    if(res != INT_MAX) {
                        take = 1 + res;
                    }
                }
                int notTake = prev[target];
                curr[target] = min(take, notTake);
            }
            prev = curr;
        }
        if(prev[amount] == INT_MAX) return -1;
        return prev[amount];
    }
};

class Solution_Memoisation {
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