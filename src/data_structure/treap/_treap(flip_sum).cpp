struct Node {
	int l = -1, r = -1;
	ll val, sum, lazy = 0;
	int pr, sz = 1;
	bool rev = false;
	inline static mt19937 rng;
	Node(ll val) : val(val), sum(val), pr(rng()) {}
	void apply(bool op_rev, ll add) {
		if (op_rev) {
			swap(l, r);
			rev ^= 1;
		}
		if (add) {
			val += add;
			sum += add * sz;
			lazy += add;
		}
	}
	void push();
	void recalc();
};
vector<Node> tree;
int cnt(int node) { return ~node ? tree[node].sz : 0; }
void Node::push() {
	if (!rev && !lazy) return;
	if (~l) tree[l].apply(rev, lazy);
	if (~r) tree[r].apply(rev, lazy);
	rev = lazy = 0;
}
void Node::recalc() {
	sz = 1;
	sum = val;
	if (~l) {
		sz += tree[l].sz;
		sum += tree[l].sum;
	}
	if (~r) {
		sz += tree[r].sz;
		sum += tree[r].sum;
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
void upd(int &root, int l, int r, bool op_rev, ll add) {
	auto [a, bc] = split(root, l);
	auto [b, c] = split(bc, r - l + 1);
	tree[b].apply(op_rev, add);
	root = merge(merge(a, b), c);
}
ll qry(int &root, int l, int r) {
	auto [a, bc] = split(root, l);
	auto [b, c] = split(bc, r - l + 1);
	ll res = tree[b].sum;
	root = merge(merge(a, b), c);
	return res;
}
