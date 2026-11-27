// 2*2검정색 아니도록  뒤집는 최소 횟수
vector<string> v(n); // n*m
constexpr int INF = 1e9;
int M = 1 << (m + 1);
int FULL = M - 1;
int bad = 1 | (1 << (m - 1)) | (1 << m);
vector<int> dp(M, INF);
dp[0] = 0;
for (int i = 0; i < n; i++) {
	for (int j = 0; j < m; j++) {
		vector<int> ndp(M, INF);
		bool black = v[i][j] == '#';
		for (int mask = 0; mask < M; mask++) {
			if (dp[mask] == INF) continue;
			int nxt = (mask << 1) & FULL;
			ndp[nxt] = min(ndp[nxt], dp[mask] + black);
			if (!black) continue;
			if (i && j && (mask & bad) == bad) continue;
			ndp[nxt | 1] = min(ndp[nxt | 1], dp[mask]);
		}
		swap(dp, ndp);
	}
}
int res = *min_element(dp.begin(), dp.end());
