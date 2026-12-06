/**
 * Description: Eulerian path starting at \texttt{src} if it exists,
	 * visits all edges exactly once. Works for both directed and
	 * undirected. Returns vector of \{vertex,label of edge to vertex\}.
	 * Second element of first pair is always $-1$.
 * Time: O(N+M)
 * Source: USACO Training, MIT ICPC Notebook
 * Verification:
	* directed -> https://open.kattis.com/problems/eulerianpath
	* undirected -> USACO Training 3.3, Riding the Fences
 */
struct Euler {
	int n{};
	vector<vector<pair<int, int>>> adj;
	vector<vector<pair<int, int>>::iterator> its;
	vector<bool> used;
	void init(const int _n)
	{
		n = _n;
		adj.resize(n);
	}
	void add_edge(int a, int b, const bool directed = false)
	{
		int m = static_cast<int>(used.size());
		used.push_back(false);
		adj[a].emplace_back(b, m);
		if (!directed) adj[b].emplace_back(a, m);
	}
	vector<pair<int, int>> solve(int src = 0)
	{
		its.resize(n);
		for (int i = 0; i < n; i++) its[i] = adj[i].begin();
		vector<pair<int, int>> ans, s = { {src, -1} }; // {{vert,prev vert},edge label}
		int lst = -1; // ans generated in reverse order
		while (!s.empty()) {
			const int x = s.back().first;
			auto& it = its[x], en = adj[x].end();
			while (it != en && used[it->second]) ++it;
			if (it == en) { // no more edges out of vertex
				if (lst != -1 && lst != x) return {};
				// not a path, no tour exists
				ans.push_back(s.back()); s.pop_back(); if (!s.empty()) lst = s.back().first;
			}
			else s.push_back(*it), used[it->second] = 1;
		} // must use all edges
		if (ans.size() != used.size() + 1) {
			return {};
		}
		ranges::reverse(ans);
		return ans;
	}
};