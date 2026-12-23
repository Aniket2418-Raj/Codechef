class Solution {
public:
    long long appealSum(string s) {

        vector<int> prev(26, -1);

        long long curr = 0;
        long long ans = 0;

        for(int i = 0; i < s.size(); i++) {

            int x = s[i] - 'a';

            curr += i - prev[x];

            ans += curr;

            prev[x] = i;
        }

        return ans;
    }
};