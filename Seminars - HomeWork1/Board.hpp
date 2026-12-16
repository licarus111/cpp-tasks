#pragma once
#include <vector>

class Board {
public:
  Board(int rows, int columns, int mines);

  bool Open(int r, int c);
  void Flag(int r, int c);
  void SetMines(int mines);
  void Print();
  bool CheckWin();

private:
  struct Cell {
    bool mine_ = false;
    bool flagged_ = false;
    bool opened_ = false;
    int adj = 0;
  };

  int rows_;
  int columns_;
  int mines_;

  int closed_;
  std::vector<std::vector<Cell>> grid_;

  static int CountAdj(int x, int y);
  void FirstMoveUpdate(int x, int y);

};
