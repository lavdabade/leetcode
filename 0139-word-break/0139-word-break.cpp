class Solution {
private:
    bool wordBreak(int idx, int n, string &s, set<string> &st, vector<int> &dp) {
        // cout << "cal: " << idx << " " << n << endl;
        if(idx == n) return true;
        if(dp[idx] != -1) return dp[idx];
        for(int i=idx; i<=n; i++) {
            // cout << "checking: " << s.substr(idx, i-idx) << endl;
            if(st.find(s.substr(idx, i-idx)) != st.end()) {
                if(wordBreak(i, n, s, st, dp)) return dp[idx] = true;
            }
        }
        return dp[idx] = false;
    }

public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();
        set<string> st;
        for(auto it: wordDict) {
            st.insert(it);
        }
        vector<int> dp(n, -1);
        return wordBreak(0, n, s, st, dp);
    }
};