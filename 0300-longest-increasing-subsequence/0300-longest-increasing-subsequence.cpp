class Solution {
private:
    int lengthOfLIS(int idx, int prevIdx, int n, vector<int> &nums, vector<vector<int>> &dp) {
        if(idx == n) return 0;
        if(dp[idx][prevIdx+1] != -1) return dp[idx][prevIdx+1];
        int take = 0;
        if(prevIdx == -1 || nums[idx] > nums[prevIdx]) take = 1 + lengthOfLIS(idx+1, idx, n, nums, dp);
        int notTake = lengthOfLIS(idx+1, prevIdx, n, nums, dp);
        return dp[idx][prevIdx+1] = max(take, notTake);
    }

public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return lengthOfLIS(0, -1, n, nums, dp);
    }
};

class Solution_Recursion {
private:
    int lengthOfLIS(int idx, int prevIdx, int n, vector<int> &nums) {
        if(idx == n) return 0;
        int take = 0;
        if(prevIdx == -1 || nums[idx] > nums[prevIdx]) take = 1 + lengthOfLIS(idx+1, idx, n, nums);
        int notTake = lengthOfLIS(idx+1, prevIdx, n, nums);
        return max(take, notTake);
    }

public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        return lengthOfLIS(0, -1, n, nums);
    }
};