class Solution {
public:
    int flipLights(int n, int presses) {
        set<string> st;

        int m = min(n, 6);

        for (int mask = 0; mask < 16; mask++) {

            int cnt = __builtin_popcount(mask);

            if (cnt > presses) continue;

            if ((presses - cnt) % 2 != 0) continue;

            string s(m, '1');

            for (int i = 0; i < m; i++) {

                int pos = i + 1;

                if (mask & 1)
                    s[i] = (s[i] == '1' ? '0' : '1');

                if ((mask & 2) && pos % 2 == 0)
                    s[i] = (s[i] == '1' ? '0' : '1');

                if ((mask & 4) && pos % 2 == 1)
                    s[i] = (s[i] == '1' ? '0' : '1');

                if ((mask & 8) && pos % 3 == 1)
                    s[i] = (s[i] == '1' ? '0' : '1');
            }

            st.insert(s);
        }

        return st.size();
    }
};