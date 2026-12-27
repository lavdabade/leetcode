class Solution {
public:
    int minimumMountainRemovals(vector<int>& arr) {
        int n = arr.size();
        vector<int> forword(n, 1);
        vector<int> backword(n, 1);
        for(int i=1; i<n; i++) {
            for(int j=0; j<i; j++) {
                if(arr[i] > arr[j] && forword[i] < forword[j] + 1) {
                    forword[i] = forword[j] + 1;
                }
            }
        }
        for(int i=n-2; i>=0; i--) {
            for(int j=n-1; j>i; j--) {
                if(arr[i] > arr[j] && backword[i] < backword[j] + 1) {
                    backword[i] = backword[j] + 1;
                }
            }
        }
        int maxi = 0;
        for(int i=0; i<n; i++) {
            if(forword[i] > 1 && backword[i] > 1) {
                maxi = max(maxi, forword[i] + backword[i] -1);
            }
        }
        return arr.size() - maxi;
    }
};