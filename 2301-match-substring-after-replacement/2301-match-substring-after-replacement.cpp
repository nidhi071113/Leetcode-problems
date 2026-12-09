class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMatch[128][128] = {};
        for (int c = 0; c < 128; c++) {
            canMatch[c][c] = true;
        }
        for (const auto& p : mappings) {
            canMatch[static_cast<unsigned char>(p[0])][static_cast<unsigned char>(p[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int i = 0; i <= n - m; i++) {
            int j = 0;
            while (j < m && canMatch[static_cast<unsigned char>(sub[j])][static_cast<unsigned char>(s[i + j])]) {
                j++;
            }
            if (j == m) {
                return true;
            }
        }

        return false;
    }
};