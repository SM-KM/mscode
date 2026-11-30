#include <limits>
#include <optional>
#include <print>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct Result {
  /// D(n)
  Matrix dist;
  /// N(n): predecessor of j on a shortest i->j path
  std::vector<std::vector<std::optional<int>>> pred;
};

/// W[i][j] = edge weight, INF if no edge, 0 on the diagonal
Result floyd_warshall(const Matrix& W, bool trace = false) {
  const int n = static_cast<int>(W.size());
  Matrix D = W;
  std::vector pred(n, std::vector<std::optional<int>>(n));

  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      if (i != j && W[i][j] < INF) pred[i][j] = i;

  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      if (D[i][k] == INF) continue;
      for (int j = 0; j < n; ++j) {
        if (D[k][j] == INF) continue;
        if (D[i][k] + D[k][j] < D[i][j]) {
          if (trace)
            std::println(" k={}: d{}{} {} -> {}", k + 1, i + 1, j + 1,
                         D[i][j] == INF ? "inf" : std::to_string(D[i][j]),
                         D[i][k] + D[k][j]);
          D[i][j] = D[i][k] + D[k][j];
          pred[i][j] = pred[k][j];
        }
      }
    }
    /// In-place update is safe: row k and column k do not change during pass K,
    /// so one matrix (O(n^2) space) is enough of n+1 matrices
  }
  return {D, pred};
}

/// Rebuild the path i -> j from the predecessor matrix
std::vector<int> path(const Result& r, int i, int j) {
  if (i != j && !r.pred[i][j]) return {};
  std::vector<int> p{j};
  // clang-format off
  while (j != i) { j = *r.pred[i][j]; p.insert(p.begin(), j); }
  return p;
  // clang-format on
}
