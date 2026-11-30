#include <limits>
#include <optional>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct Result {
  Matrix dist;
  std::vector<std::vector<std::optional<int>>> pred;
};
