#pragma once

#include <functional>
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







