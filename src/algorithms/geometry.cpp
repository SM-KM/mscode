// clang-format off
#include <algorithm>
struct Point { long long x, y; };

/// > 0; r is left of p->q (counte clockwire) < 0: right (clockwise)
constexpr long long orient(Point p, Point q, Point r) {
    return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
};

constexpr bool on_segment(Point p, Point q, Point r) {
    return std::min(p.x, q.x) <= r.x && r.x <= std::max(p.x, q.x) &&
	   std::min(p.y, q.y) <= r.y && r.y <= std::max(p.y, q.y);
}
