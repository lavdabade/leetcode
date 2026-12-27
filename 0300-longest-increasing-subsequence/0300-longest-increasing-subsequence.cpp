class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n+1, 1);
        int ans = 1;
        for(int idx=1; idx<n; idx++) {
            for(int prevIdx=0; prevIdx<idx; prevIdx++) {
                if(nums[idx] > nums[prevIdx]) {
                    if(dp[idx] < dp[prevIdx] + 1) {
                        dp[idx] = dp[prevIdx] + 1;
                        ans = max(dp[idx], ans);
                    }
                }
            }
        }
        return ans;
    }
};

class Solution_SpaceOptimisation {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> prev(n+1, 0);
        for(int idx=n-1; idx>=0; idx--) {
            vector<int> curr(n+1, 0);
            for(int prevIdx=idx-1; prevIdx>=-1; prevIdx--) {
                int take = 0;
                if(prevIdx == -1 || nums[idx] > nums[prevIdx]) take = 1 + prev[idx+1];
                int notTake = prev[prevIdx+1];
                curr[prevIdx+1] = max(take, notTake);
            }
            prev = curr;
        }
        return prev[0];
    }
};

class Solution_Tabulation {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
        for(int idx=n-1; idx>=0; idx--) {
            for(int prevIdx=idx-1; prevIdx>=-1; prevIdx--) {
                int take = 0;
                if(prevIdx == -1 || nums[idx] > nums[prevIdx]) take = 1 + dp[idx+1][idx+1];
                int notTake = dp[idx+1][prevIdx+1];
                dp[idx][prevIdx+1] = max(take, notTake);
            }
        }
        return dp[0][0];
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