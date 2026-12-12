#include <algorithm>
#include <string>

// clang-format off
struct Point { long long x, y; };

/// > 0; r is left of p->q (counte clockwire) < 0: right (clockwise)
constexpr long long orient(Point p, Point q, Point r) {
    return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
};

constexpr bool on_segment(Point p, Point q, Point r) {
    return std::min(p.x, q.x) <= r.x && r.x <= std::max(p.x, q.x) &&
	   std::min(p.y, q.y) <= r.y && r.y <= std::max(p.y, q.y);
}

constexpr int sign(long long v) { return (v > 0) - (v < 0);}

/// Segments intersect from CLRS
constexpr bool segments_intersect(Point p1, Point p2, Point p3, Point p4) {
    long long d1 = orient(p3, p4, p1);
    long long d2 = orient(p3, p4, p2);
    long long d3 = orient(p1, p2, p3);
    long long d4 = orient(p1, p2, p4);

    // Proper crossing: each segments endpoints are on oppositte sides of the other
    if(sign(d1) * sign(d2) < 0 && sign(d3) * sign(d4) < 0) return true;
    // Touching cases: and endpoint lies on the other segment
    if(d1 == 0 && on_segment(p3, p4, p1)) return true;
    if(d2 == 0 && on_segment(p3, p4, p2)) return true;
    if(d3 == 0 && on_segment(p1, p2, p3)) return true;
    if(d4 == 0 && on_segment(p1, p2, p4)) return true;
    return false;
}


static_assert(orient({1, 1}, {7, 4}, {3, 5}) == 18);


/// Plane sweep
struct P { double x, y; };
struct Seg { std::string name; P top, bot; };
