class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        map<tuple<int, int, int>, bool> memo;
        int n = s1.size(), m = s2.size();
        function<bool(int, int, int)> dfs =
            [&](int i, int j, int diff) -> bool {
                auto state = make_tuple(i, j, diff);
                if (auto it = memo.find(state); it != memo.end()) {
                    return it->second;
                }
                if (i == n && j == m) {
                    return memo[state] = (diff == 0);
                }
                // Parse a numeric prefix in s1.
                int value = 0;
                for (int p = i; p < n && p < i + 3 && isdigit(s1[p]); ++p) {
                    value = value * 10 + (s1[p] - '0');
                    if (dfs(p + 1, j, diff + value)) {
                        return memo[state] = true;
                    }
                }
                // Parse a numeric prefix in s2.
                value = 0;
                for (int p = j; p < m && p < j + 3 && isdigit(s2[p]); ++p) {
                    value = value * 10 + (s2[p] - '0');
                    if (dfs(i, p + 1, diff - value)) {
                        return memo[state] = true;
                    }
                }
                // Use a letter from the lagging string to close the gap.
                if (diff > 0 && j < m && isalpha(s2[j])) {
                    if (dfs(i, j + 1, diff - 1)) {
                        return memo[state] = true;
                    }
                } else if (diff < 0 && i < n && isalpha(s1[i])) {
                    if (dfs(i + 1, j, diff + 1)) {
                        return memo[state] = true;
                    }
                } else if (diff == 0 &&
                           i < n && j < m &&
                           isalpha(s1[i]) && isalpha(s2[j]) &&
                           s1[i] == s2[j]) {
                    if (dfs(i + 1, j + 1, 0)) {
                        return memo[state] = true;
                    }
                }

                return memo[state] = false;
            };

        return dfs(0, 0, 0);
    }
};