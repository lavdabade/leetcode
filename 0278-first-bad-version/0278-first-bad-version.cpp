// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int right = n;
        int left = 1;
        int ans = n;
        while(left <= right) {
            int mid = left + (right - left) / 2;
            if(!isBadVersion(mid)) {
                left = mid+1;
            }
            else {
                ans = mid;
                right = mid-1;
            }
        }
        return ans;
    }
};