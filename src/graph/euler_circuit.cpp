// 양방향
// 회로: 모든 정점 차수가 짝수
// 경로: 홀수 차수 정점 0개 or 2개
struct Edge { int to, rev, cnt; };
auto dfs = [&](auto &&dfs, int cur) -> void {
	while (!adj[cur].empty()) {
		auto &edge = adj[cur].back();
		if (edge.cnt == 0) adj[cur].pop_back();
		else {
			--edge.cnt;
			--adj[edge.to][edge.rev].cnt;
			dfs(dfs, edge.to);
		}
	}
	nodes.push_back(cur);
};

// 단방향
// 회로: 모든 정점 indeg=outdeg
// 경로: 시작점 outdeg=indeg+1, 끝점 indeg=outdeg+1, 나머지 indeg=outdeg
auto dfs = [&](auto &&dfs, int cur) -> void {
	while (!adj[cur].empty()) {
		auto &[nxt, cnt] = adj[cur].back();
		int tmp = nxt; // dangling 방지
		if (--cnt == 0) adj[cur].pop_back();
		dfs(dfs, tmp);
	}
	nodes.push_back(cur);
};
dfs(dfs, start);
reverse(nodes.begin(), nodes.end());

// 모든 간선만 지나면 되므로 고립정점 존재해도 상관x
// start는 간선과 연결되어 있는 정점 아무거나 사용
// 회로 존재하면 회로가, 경로만 존재하면 경로가 구해짐
