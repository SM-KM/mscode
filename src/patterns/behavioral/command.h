#pragma once

struct Player {
  int x{0}, y{0};
  int gold{0};
};

class Command {
public:
  virtual ~Command() = default;
  virtual void execute() = 0;
};
