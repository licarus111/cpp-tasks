#pragma once
#include <vector>
#include <stdexcept>

class Board {
public:
  Board(int rows, int columns, int mines);

  bool Open(int r, int c);

  void Flag(int r, int c);

  void SetMines(int mines, int ignored_r, int ignored_c);

  void Print();

  bool CheckWin();

  int GetFlagged() const { return flagged_; }

private:
  struct Cell {
    bool mine = false;
    bool flagged = false;
    bool opened = false;
    int adj = 0;
  };

  int rows_;
  int columns_;
  int mines_;

  int opened_ = 0;
  int flagged_ = 0;
  std::vector<std::vector<Cell> > grid_;

  void Update(int r, int c);
  void CheckRange(int r, int c);
};

class CommandError : public std::runtime_error {
public:
  explicit CommandError(const std::string &msg) : std::runtime_error(msg) {
  }
};

