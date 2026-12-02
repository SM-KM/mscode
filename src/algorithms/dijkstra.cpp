#include <functional>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// clang-format off
struct Edge { int to; int w; };
constexpr int INF = std::numeric_limits<int>::max();

struct Result { std::vector<int> d; std::vector<int> pi; };
// clang-format on

Result dijkstra(const std::vector<std::vector<Edge>>& adj, int s) {
  const int n = static_cast<int>(adj.size());
  std::vector<int> d(n, INF), pi(n, -1);
  std::vector<bool> done(n, false);
  using Item = std::pair<int, int>;
  std::priority_queue<Item, std::vector<Item>, std::greater<>> Q;

  // clang-format off
  d[s] = 0;
  Q.push({0, s});
  while (!Q.empty()) {
    auto [du, u] = Q.top(); Q.pop();
    if(done[u]) continue;
    done[u] = true;
    for(auto [v, w] : adj[u]) {
	if(d[u] + w < d[v]) {
	    d[v] = d[u] + w;
	    pi[v] = u;
	    Q.push({d[v], v});
	}
    }
  }
  return {d, pi};
}

std::string path_to(const Result& r, int v, const std::string& names) {
    if(r.pi[v] == -1) return std::string(1, names[v]);
    return path_to(r, r.pi[v], names) + "->" + names[v];
}
