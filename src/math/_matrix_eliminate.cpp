// a: n x m (m - 1 variables, n equations)
int eliminate(int n, int m, vector<vector<ll>> &a) {
    int r = 0;
    for (int c = 0; c < m - 1 && r < n; c++) {
        int p = r;
        while (p < n && !a[p][c]) ++p;
        if (p == n) continue;
        swap(a[r], a[p]);
        ll mul = modInv(a[r][c]);
        for (int j = c; j < m; j++) a[r][j] = a[r][j] * mul % MOD;
        for (int i = 0; i < n; i++) if (i != r) {
            mul = a[i][c];
            if (!mul) continue;
            for (int j = c; j < m; j++) {
                a[i][j] -= a[r][j] * mul;
                a[i][j] %= MOD;
            }
        }
        ++r;
    }
    return r;
}

//
int rank = eliminate(n, m, a);
for (int i = rank; i < n; i++) {
    if (a[i][m - 1]) // 해 없음
}

// 해가 존재한다면:
int free = m - 1 - rank;
// free == 0: 유일해
// free > 0: 자유변수 존재
