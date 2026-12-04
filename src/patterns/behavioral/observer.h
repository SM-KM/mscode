#pragma once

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
