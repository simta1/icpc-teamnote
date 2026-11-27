constexpr ll MOD = 998'244'353;
struct Node {
	int l = -1, r = -1;
	ll sum, lm = 1, la = 0, val;
	int pr, sz = 1;
	bool rev = false;
	inline static mt19937 rng;
	Node(int val) : sum(val), val(val), pr(rng()) {}
	void apply(bool op_rev, ll mul, ll add) {
		if (op_rev) {
			swap(l, r);
			rev ^= 1;
		}
		if (mul != 1 || add) {
			val = (val * mul + add) % MOD;
			sum = (sum * mul + add * sz) % MOD;
			lm = lm * mul % MOD;
			la = (la * mul + add) % MOD;
		}
	}
	void push();
	void recalc();
};
vector<Node> tree;
int cnt(int node) { return ~node ? tree[node].sz : 0; }
void Node::push() {
	if (!rev && lm == 1 && !la) return;
	if (~l) tree[l].apply(rev, lm, la);
	if (~r) tree[r].apply(rev, lm, la);
	rev = 0, lm = 1, la = 0;
}
void Node::recalc() {
	sz = 1;
	sum = val;
	if (~l) {
		sz += tree[l].sz;
		sum += tree[l].sum;
		if (sum >= MOD) sum -= MOD;
	}
	if (~r) {
		sz += tree[r].sz;
		sum += tree[r].sum;
		if (sum >= MOD) sum -= MOD;
	}
}
pair<int, int> split(int node, int k) {
	if (!~node) return {-1, -1};
	tree[node].push();
	if (cnt(tree[node].l) >= k) {
		auto [a, b] = split(tree[node].l, k);
		tree[node].l = b;
		tree[node].recalc();
		return {a, node};
	}
	auto [a, b] = split(tree[node].r, k - cnt(tree[node].l) - 1);
	tree[node].r = a;
	tree[node].recalc();
	return {node, b};
}
int merge(int a, int b) {
	if (!~a) return b;
	if (!~b) return a;
	if (tree[a].pr > tree[b].pr) {
		tree[a].push();
		tree[a].r = merge(tree[a].r, b);
		tree[a].recalc();
		return a;
	}
	tree[b].push();
	tree[b].l = merge(a, tree[b].l);
	tree[b].recalc();
	return b;
}
void insert(int &root, int idx, int node) {
	auto [a, b] = split(root, idx);
	root = merge(merge(a, node), b);
}
void erase(int &root, int idx) {
	auto [a, bc] = split(root, idx);
	auto [b, c] = split(bc, 1);
	root = merge(a, c);
}

template <typename F>
void f(int &root, int l, int r, F f) {
	auto [a, bc] = split(root, l);
	auto [b, c] = split(bc, r - l + 1);
	assert(~b);
	f(b);
	root = merge(merge(a, b), c);
}

// reverse(root, l, r)
f(root, l, r, [&](int node) {
	tree[node].apply(true, 1, 0);
});
// upd(root, l, r, mul, add)
f(root, l, r, [&](int node) {
	tree[node].apply(false, mul, add);
});
// qry(root, l, r)
f(root, l, r, [&](int node) {
	cout << tree[node].sum << "\n";
});
