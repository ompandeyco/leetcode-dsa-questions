class Solution {
    string a, b;
    int n, m;
    bool visited[41][41][2000] = {};

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        // A visited state that had succeeded would have ended the search,
        // so reaching it again means it fails.
        bool &seen = visited[i][j][diff + 1000];
        if (seen) return false;
        seen = true;

        // Expand a number in s1
        if (diff <= 0 && i < n && isdigit(a[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(a[k]); k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) return true;
            }
        }

        // Expand a number in s2
        if (diff >= 0 && j < m && isdigit(b[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(b[k]); k++) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - num)) return true;
            }
        }

        if (diff == 0) {
            // Both letters must match
            if (i < n && j < m && isalpha(a[i]) && a[i] == b[j])
                return dfs(i + 1, j + 1, 0);
        } else if (diff > 0) {
            // A letter in s2 matches a wildcard from s1
            if (j < m && isalpha(b[j]))
                return dfs(i, j + 1, diff - 1);
        } else {
            // A letter in s1 matches a wildcard from s2
            if (i < n && isalpha(a[i]))
                return dfs(i + 1, j, diff + 1);
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        n = a.size();
        m = b.size();
        memset(visited, 0, sizeof(visited));
        return dfs(0, 0, 0);
    }
};