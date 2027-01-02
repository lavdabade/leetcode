class Solution {
public:
    int secondHighest(string s) {
        int max1 = INT_MIN;
        int max2 = INT_MIN;
        for(auto it: s) {
            if(it >= '0' && it <= '9') {
                int num = it - '0';
                if(num > max1) {
                    max2 = max1;
                    max1 = num;
                }
                else if(num > max2 && num != max1) {
                    max2 = num;
                }
            }
        }
        if(max2 == INT_MIN) return -1;
        return max2;
    }
};