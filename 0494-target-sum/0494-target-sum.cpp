class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(abs(target) > sum) return 0;
        sum += target;
        if(sum%2 != 0) return 0;
        sum /= 2;
        int n = nums.size();
        vector<int> prev(sum+1, 0);
        prev[0] = 1;
        for(int idx=n-1; idx>=0; idx--) {
            vector<int> curr(sum+1, 0);
            for(int currSum=0; currSum<=sum; currSum++) {
                int notTake = prev[currSum];
                int take = 0;
                if(nums[idx] <= currSum) {
                    take = prev[currSum-nums[idx]];
                }
                curr[currSum] = take + notTake;
            }
            prev = curr;
        }
        return prev[sum];
    }
};

class Solution_Tabulation {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(abs(target) > sum) return 0;
        sum += target;
        if(sum%2 != 0) return 0;
        sum /= 2;
        int n = nums.size();
        vector<vector<int>> dp(n+1, vector<int>(sum+1, 0));
        dp[n][0] = 1;
        for(int idx=n-1; idx>=0; idx--) {
            for(int currSum=0; currSum<=sum; currSum++) {
                int notTake = dp[idx+1][currSum];
                int take = 0;
                if(nums[idx] <= currSum) {
                    take = dp[idx+1][currSum-nums[idx]];
                }
                dp[idx][currSum] = take + notTake;
            }
        }
        return dp[0][sum];
    }
};

class Solution_Memoisation {
private:
    int findTargetSumWays(int idx, int sum, int n, vector<int> &nums, vector<vector<int>> &dp) {
        if(idx == n) {
            if(sum == 0) return 1;
            return 0;
        }
        if(dp[idx][sum] != -1) return dp[idx][sum];
        int notTake = findTargetSumWays(idx+1, sum, n, nums, dp);
        int take = 0;
        if(nums[idx] <= sum) {
            take = findTargetSumWays(idx+1, sum-nums[idx], n, nums, dp);
        }
        return dp[idx][sum] = take + notTake;
    }

public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(abs(target) > sum) return 0;
        sum += target;
        if(sum%2 != 0) return 0;
        sum /= 2;
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(sum+1, -1));
        return findTargetSumWays(0, sum, n, nums, dp);
    }
};

class Solution_Recursion {
private:
    int findTargetSumWays(int idx, int sum, int n, vector<int> &nums) {
        if(idx == n) {
            if(sum == 0) return 1;
            return 0;
        }
        int notTake = findTargetSumWays(idx+1, sum, n, nums);
        int take = 0;
        if(nums[idx] <= sum) {
            take = findTargetSumWays(idx+1, sum-nums[idx], n, nums);
        }
        return take + notTake;
    }

public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        sum += target;
        if(sum%2 != 0) return 0;
        sum /= 2;
        int n = nums.size();
        return findTargetSumWays(0, sum, n, nums);
    }
};