#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <memory>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

/// Clasic observer
/// Observer / Signals & Slots

template <typename E> struct IObserver {
  virtual ~IObserver() = default;
  virtual void on_event(const E &) = 0;
};

template <typename E> class Subject {
  std::vector<IObserver<E> *> obs_;

public:
  void attach(IObserver<E> &o) { obs_.push_back(&o); }
  void detach(IObserver<E> &o) { std::erase(obs_, &o); }
  // clang-format off
  void notify(const E& e) { auto copy = obs_; for(auto* o : copy) o->on_event(e); };
};

struct HealthChanged { int hp; };
struct HealthBar final : IObserver<HealthChanged> {
    void on_event(const HealthChanged& e) override {};
};

/// Signal / slot
class Connection {
    std::function<void()> disconnect_;

public:
    Connection() = default;
    explicit Connection(std::function<void()> d) : disconnect_{std::move(d)} {}
    void disconnect() { if(disconnect_) { std::exchange(disconnect_, nullptr)(); } };
    bool connected() const { return static_cast<bool>(disconnect_); }
};

class ScopedConnection {
    Connection c_;

public:
    ScopedConnection() = default;
    ScopedConnection(Connection c) : c_{std::move(c)} {}
    ScopedConnection(ScopedConnection&&) noexcept = default;
    ScopedConnection& operator=(ScopedConnection& o) noexcept {
	c_.disconnect(); c_ = std::move(o.c_);
	return *this;
    }
    ScopedConnection(const ScopedConnection&) = delete;
    ScopedConnection& operator=(const ScopedConnection&) = delete;
    ~ScopedConnection() { c_.disconnect(); };
};

template<typename Sig> class Signal;
template<typename... Args>
class Signal<void(Args...)> {
    struct Slot { std::size_t id; std::function<void(Args...)> fn;
	std::shared_ptr<bool> alive; };
    struct State { std::vector<Slot> slots; std::size_t next{1}; };
    std::shared_ptr<State> st_ = std::make_shared<State>();

public:
    template<typename F> requires std::invocable<F&, Args...>
    [[nodiscard]] Connection connect(F&& f) {
	auto id = st_->next++;
	auto alive = std::make_shared<bool>(true);
	st_->slots.push_back({id, std::forward<F>(f), alive});
	return Connection{[w = std::weak_ptr<State>(st_), id] {
	    if(auto s = w.lock()) {
		auto it = std::ranges::find(s->slots, id, &Slot::id);
		if(it != s->slots.end()) { *it->alive = false; s->slots.erase(it); }
	    }
	}};
    }

    void emit(Args... args) const {
	auto snapshot = st_->slots;
	for(auto& s : snapshot) if (*s.alive) s.fn(args...);
    }
    std::size_t size() const { return st_->slots.size(); }
};

// clang-format on
/// Typed event bus
template <typename E>
concept Event = std::is_class_v<E> && std::copy_constructible<E>;
class EventBus {
  std::unordered_map<std::type_index,
                     std::vector<std::function<void(const void *)>>>
      handlers_;

public:
  template <Event E, std::invocable<const E &> F> void subscribe(F f) {
    handlers_[typeid(E)].push_back([f = std::move(f)](const void *p) mutable {
      f(*static_cast<const E *>(p));
    });
  }

  // clang-format off
  template <Event E> void publish(const E &e) const {
    if (auto it = handlers_.find(typeid(E)); it != handlers_.end())
      for (auto &h : it->second) h(&e);
  }
};

struct EnemyKilled { std::string enemy; };
struct LevelCompleted { int level; };

// clang-format off
class Achievements {
  int kills_{0};

public:
  explicit Achievements(EventBus &bus) {
    bus.subscribe<EnemyKilled>([this](const EnemyKilled &e) {
      ++kills_; if (kills_ == 1) { }; if (kills_ == 3) { };
    });
    bus.subscribe<LevelCompleted>([] (const LevelCompleted& e){});
  }
};
static_assert(Event<EnemyKilled> && !Event<int>);
