struct Hash61 {
	static constexpr ll MOD = (1LL << 61) - 1;
	static ll mul(ll a, ll b) {
		__int128_t x = __int128_t(a) * b;
		ll res = (x >> 61) + (x & MOD);
		return res >= MOD ? res - MOD : res;
	}
	static auto make_bases(int seed) {
		mt19937_64 rng(seed);
		uniform_int_distribution<ll> dist(257, MOD - 2);
		ll x = dist(rng), y;
		do { y = dist(rng); } while (x == y);
		return pair{x, y};
	}
};
template <int SEED = 0>
struct Hashing : Hash61 {
	inline static const ll X = make_bases(SEED).first;
	inline static vector<ll> x = {1};
	vector<ll> h;
	Hashing(const string &st) : h(st.size() + 1) {
		while (x.size() <= st.size()) x.push_back(mul(x.back(), X));
		for (int i = 1; i < h.size(); i++) {
			h[i] = mul(h[i - 1], X) + (unsigned char)st[i - 1];
			if (h[i] >= MOD) h[i] -= MOD;
		}
	}
	ll get(int s, int e) const { // [s, e)
        ll res = h[e] - mul(h[s], x[e - s]);
        return res >= 0 ? res : res + MOD;
	}
};
template <int SEED = 0>
struct Hashing2D : Hash61 {
	inline static const auto bases = make_bases(SEED);
	inline static vector<ll> x = {1}, y = {1};
	vector<vector<ll>> h;
	Hashing2D(const vector<vector<int>> &v) {
		auto [X, Y] = bases;
		int n = v.size(), m = v[0].size();
		while (x.size() <= n) x.push_back(mul(x.back(), X));
		while (y.size() <= m) y.push_back(mul(y.back(), Y));
		h.assign(n + 1, vector<ll>(m + 1));
		for (int i = 1; i <= n; i++) {
			ll row = 0;
			for (int j = 1; j <= m; j++) {
				row = (mul(row, Y) + v[i - 1][j - 1]) % MOD;
				if (row < 0) row += MOD;
				h[i][j] = mul(h[i - 1][j], X) + row;
				if (h[i][j] >= MOD) h[i][j] -= MOD;
			}
		}
	}
	ll get(int i1, int i2, int j1, int j2) const {
		// [i1, i2) x [j1, j2)
		ll top = h[i1][j2] - mul(h[i1][j1], y[j2 - j1]);
		ll bot = h[i2][j2] - mul(h[i2][j1], y[j2 - j1]);
		if (top < 0) top += MOD;
		if (bot < 0) bot += MOD;
		ll res = bot - mul(top, x[i2 - i1]);
		return res < 0 ? res + MOD : res;
	}
};
