class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) {
            return false;
        }

        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }
            if (j == m) {
                break;
            }
            pref[i] = j;
            j++;
        }
        if (pref[n - 1] < m) {
            return true;
        }

        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }
            if (j < 0) {
                break;
            }
            suff[i] = j;
            j--;
        }

        for (int i = 0; i < n; i++) {
            int leftPos = (i == 0) ? -1 : pref[i - 1];
            int rightPos = (i == n - 1) ? m : suff[i + 1];

            if (leftPos < m && rightPos >= 0 && rightPos - leftPos >= 2) {
                return true;
            }
        }

        return false;
    }
};