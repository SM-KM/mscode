// clang-format off
#pragma once

#include <algorithm>
#include <cmath>
#include <concepts>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <variant>

/// Strategy makes an algorithm interchangeable, the context holds the whwat to
/// do, the strategy decide the how
struct Vec2 { float x{0}, y{0}; };
inline float dist(Vec2 a, Vec2 b) { return std::hypot(a.x - b.x, a.y - b.y); } 
inline Vec2 step_toward(Vec2 a, Vec2 b, float speed) {
    float d{dist(a, b)};
    if (d <= speed) return b;
    return {a.x + (b.x - a.x) / d * speed, a.y + (b.y - a.y) / d * speed};
}

struct MovementStrategy { virtual ~MovementStrategy() = default;
    virtual Vec2 next(Vec2 self, Vec2 player) = 0;
    virtual std::string_view name() const = 0;
};
    
class Chase final : public MovementStrategy {
public:
    Vec2 next(Vec2 self, Vec2 player) override { return step_toward(self, player, 1.5f); }
    std::string_view name() const override { return ""; }
};

class Flee final : public MovementStrategy {
public:
    Vec2 next(Vec2 self, Vec2 player) override {
	Vec2 away{self.x + (self.x - player.x), self.y + (self.y - player.y)};
	return step_toward(self, away, 2.0f);
    }
    std::string_view name() const override { return ""; }
};

enum class Mode { Patrol, Chase, Flee };
inline std::unique_ptr<MovementStrategy> make_strategy(Mode m) {
    switch (m) {
        case Mode::Chase: return std::make_unique<Chase>();
        case Mode::Flee:  return std::make_unique<Flee>();
        default:          return std::make_unique<Chase>();
    }
}

class Enemy {                                                   // the context
    Vec2 pos_{};
    int hp_ = 100;
    Mode mode_ = Mode::Patrol;
    std::unique_ptr<MovementStrategy> mv_ = make_strategy(mode_);
public:
    void set_hp(int hp) { hp_ = hp; }
    Vec2 pos() const { return pos_; }
    std::string_view strategy() const { return mv_->name(); }
    void update(Vec2 player) {
        Mode want = hp_ < 30 ? Mode::Flee : dist(pos_, player) < 6 ? Mode::Chase : Mode::Patrol;
        if (want != mode_) { mode_ = want; mv_ = make_strategy(want); }   // swap strategy at runtime
        pos_ = mv_->next(pos_, player);
    }
};

/// Static [policy-based] strategy
template<typename F>
concept DamageFormula = requires(const F& f, int attack, int defence) {
    { f(attack, defence) } -> std::convertible_to<int>;
};

// clang-format off
struct FlatDamage { int operator()(int atk, int def) const { return std::max(1, atk - def); } };
struct PercentDamage {
  int armor_scale = 100;
  int operator()(int atk, int def) const {
    return atk * armor_scale / (armor_scale + def);
  }
};
struct TrueDamage { int operator()(int atk, int) const { return atk; }};
// clang-format on

template <DamageFormula F> class Combat {
  [[no_unique_address]] F formula_;

public:
  explicit Combat(F f = F{}) : formula_{std::move(f)} {}
  int hit(int atk, int def) const { return formula_(atk, def); };
};

static_assert(DamageFormula<FlatDamage> && DamageFormula<PercentDamage> &&
              !DamageFormula<int>);
static_assert(sizeof(Combat<FlatDamage>) == 1);

/// Closed-set strategy with std::variant
template <typename S>
concept SpawnStrategy = requires(const S &s, int level) {
  { s.spawn_count(level) } -> std::convertible_to<int>;
};

// clang-format off
struct Easy { int spawn_count(int level) const { return 2 + level; } };
struct Normal { int spawn_count(int level) const { return 4 + 2 * level; } };
struct Hard   { int bonus = 3; int spawn_count(int level) const { return 6 + 3 * level + bonus; } };

template<SpawnStrategy... Ts>
using AnyDifficulty = std::variant<Ts...>;
using Difficulty = AnyDifficulty<Easy, Normal, Hard>;

int spawns(const Difficulty& d, int level) {
    return std::visit([&](const auto& s) { return s.spawn_count(level);  }, d);
}

/// Strategies in the STL: target selection
struct Unit { std::string name; int hp; float distance; };
using TargetOrder = std::function<bool(const Unit&, const Unit&)>;

inline const std::map<std::string, TargetOrder, std::less<>>& target_strategies() {
    static const std::map<std::string, TargetOrder, std::less<>> m {
	{"weakest", [](const Unit& a, const Unit& b) { return a.hp < b.hp; }},
	{"nearest", [](const Unit& a, const Unit& b) { return a.distance < b.distance; }},
	{"alphabetical", [](const Unit& a, const Unit& b){ return a.name < b.name; }}
    };
    return m;
}





