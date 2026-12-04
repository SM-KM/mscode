#include <string>
#include <string_view>
#include <vector>

using Adj = std::vector<std::vector<int>>;

/// Greedy: each vertex, in 'order', gets the smallest colour (1, 2, ...) not
/// used by a neighbour
std::vector<int> greedy_coloring(const Adj& g, const std::vector<int>& order) {
  const int n{static_cast<int>(g.size())};
  std::vector<int> color(n, 0);
  std::vector<bool> used(n + 2, false);
  // clang-format off
  for (int v : order) {
    for (int u : g[v]) if (color[u]) used[color[u]] = true;
    int c{1};
    while(used[c]) ++c;
    color[v] = c;
    for(int u : g[v]) if(color[u]) used[color[u]] = false;
  }
  return color;
}

bool is_proper(const Adj& g, const std::vector<int>& color) {
    for(int v{0}; v < static_cast<int>(g.size()); ++v)
	for(int u : g[v]) if(color[u] == color[v]) return false;
}

void show(std::string_view name, const std::vector<int>& color, const Adj& g) {
}






