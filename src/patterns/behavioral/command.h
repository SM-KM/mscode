#pragma once

#include <concepts>
#include <string>
#include <type_traits>

/// Turn a request into an object. Wrap what to do and on what, in an object so
/// it can be passed around, stored, queued, logged, replayed and undone.
/// A command decouples the inoker from the receiver

// clang-format off
struct Player { int x{0}, y{0}; int gold{0}; };
// clang-format on

class Command {
public:
  virtual ~Command() = default;
  virtual void execute() = 0;
  virtual void undo() = 0;
  virtual std::string name() const = 0;
  virtual bool merge(const Command &) { return false; }
};

template <typename C>
concept UndoableCommand =
    std::derived_from<C, Command> && !std::is_abstract_v<C>;

class Move final : public Command {
  Player &p_;
  int dx_, dy_;

public:
  // clang-format off
  Move(Player &p, int dx, int dy) : p_{p}, dx_{dx}, dy_{dy} {}
  void execute() override { p_.x += dx_; p_.y += dy_; }
  void undo() override { p_.x -= dx_; p_.y -= dy_; }
  // clang-format on
};
