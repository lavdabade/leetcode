class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        vector<int> ans;
        int i1=0;
        int i2=0;
        int n1=nums1.size();
        int n2=nums2.size();
        sort(nums1.begin(), nums1.end());
        sort(nums2.begin(), nums2.end());
        while(i1<n1 && i2<n2) {
            if(nums1[i1]==nums2[i2]) {
                if(ans.empty() || ans.back()!=nums1[i1]) {
                    ans.push_back(nums1[i1]);
                }
                i1++;
                i2++;
            }
            else if(nums1[i1] > nums2[i2]) {
                i2++;
            }
            else {
                i1++;
            }
        }
        return ans;
    }
};