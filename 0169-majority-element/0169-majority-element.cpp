class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int cnt=0;
        int ele=0;
        for(auto it: nums) {
            if(cnt==0) {
                ele=it;
                cnt++;
            }
            else if(ele==it) {
                cnt++;
            }
            else {
                cnt--;
            }
        }
        return ele;
    }
};