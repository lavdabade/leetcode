class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(sum%2 != 0) return false;
        sum /= 2;
        int n = nums.size();
        vector<vector<int>> dp(n+1, vector<int>(sum+1, 0));
        dp[n][0] = 1;
        for(int idx=n-1; idx>=0; idx--) {
            for(int pendingSum=0; pendingSum<=sum; pendingSum++) {
                bool take = 0;
                if(nums[idx] <= pendingSum) {
                    take = dp[idx+1][pendingSum - nums[idx]];
                }
                bool notTake = dp[idx+1][pendingSum];
                dp[idx][pendingSum] = (take || notTake);
            }
        }
        return dp[0][sum];
    }
};

class Solution_Memoisation {
private:
    bool canPartition(int idx, int pendingSum, int n, vector<int> &nums, vector<vector<int>> &dp) {
        if(idx == n) {
            if(pendingSum == 0) return true;
            return false;
        }
        if(dp[idx][pendingSum] != -1) return dp[idx][pendingSum];
        bool take = 0;
        if(nums[idx] <= pendingSum) {
            take = canPartition(idx+1, pendingSum - nums[idx], n, nums, dp);
        }
        bool notTake = canPartition(idx+1, pendingSum, n, nums, dp);
        return dp[idx][pendingSum] = (take || notTake);
    }

public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(sum%2 != 0) return false;
        sum /= 2;
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(sum+1, -1));
        return canPartition(0, sum, n, nums, dp);
    }
};

class Solution_Recursion {
private:
    bool canPartition(int idx, int pendingSum, int n, vector<int> &nums) {
        if(idx == n) {
            if(pendingSum == 0) return true;
            return false;
        }
        bool take = 0;
        if(nums[idx] <= pendingSum) {
            take = canPartition(idx+1, pendingSum - nums[idx], n, nums);
        }
        bool notTake = canPartition(idx+1, pendingSum, n, nums);
        return take || notTake;
    }

public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if(sum%2 != 0) return false;
        sum /= 2;
        int n = nums.size();
        return canPartition(0, sum, n, nums);
    }
};