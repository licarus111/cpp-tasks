#include "Board.hpp"

#include <iomanip>
#include <random>
#include <iostream>

Board::Board(int rows, int columns, int mines)
  : rows_(rows), columns_(columns), mines_(mines),
    grid_(std::vector(rows_, std::vector(columns_, Cell()))) {
}

bool Board::Open(int r, int c) {
  CheckRange(r, c);

  Cell& cell = grid_[r][c];
  if (cell.opened) {
    throw CommandError("Cell has already been opened");
  }
  if (cell.flagged) {
    throw CommandError("Cell has been flagged");
  }
  if (cell.mine) {
    cell.opened = true;
    return false;
  }
  Update(r, c);
  return true;
}

void Board::Flag(int r, int c) {
  CheckRange(r, c);

  Cell& cell = grid_[r][c];
  if (cell.opened) {
    throw CommandError("Cell has been opened");
  }
  flagged_ += cell.flagged ? -1 : 1;
  cell.flagged = !grid_[r][c].flagged;
}

void Board::SetMines(int mines, int ignored_r, int ignored_c) {
  CheckRange(ignored_r, ignored_c);

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> rowDist(0, rows_ - 1);
  std::uniform_int_distribution<int> colDist(0, columns_ - 1);

  int placed = 0;
  while (placed < mines) {
    int r = rowDist(gen);
    int c = colDist(gen);

    Cell& cell = grid_[r][c];

    if (cell.mine) {
      continue;
    }
    if (r == ignored_r && c == ignored_c) {
      continue;
    }

    cell.mine = true;
    ++placed;

    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) {
          continue;
        }
        int nr = r + dr;
        int nc = c + dc;
        if (nr < 0 || nr >= rows_ || nc < 0 || nc >= columns_) {
          continue;
        }
        ++grid_[nr][nc].adj;
      }
    }
  }
}


void Board::Print() {
  std::cout << std::setw(3) << ' ';
  for (int c = 0; c < columns_; ++c) std::cout << std::setw(3) << c + 1;
  std::cout << '\n';

  for (int r = 0; r < rows_; ++r) {
    std::cout << std::setw(3) << r + 1;
    for (int c = 0; c < columns_; ++c) {
      const Cell& cell = grid_[r][c];
      char symbol = '#';
      if (cell.flagged) symbol = 'F';
      else if (cell.opened && cell.mine) symbol = '*';
      else if (cell.opened && cell.adj == 0) symbol = '.';
      else if (cell.opened) symbol = static_cast<char>('0' + cell.adj);
      std::cout << std::setw(3) << symbol;
    }
    std::cout << '\n';
  }
}

bool Board::CheckWin() { return opened_ == rows_ * columns_ - mines_; }

void Board::Update(int r, int c) {
  if (r < 0 || r >= rows_ || c < 0 || c >= columns_) {
    return;
  }
  Cell& cell = grid_[r][c];

  if (cell.opened || cell.flagged || cell.mine) {
    return;
  }

  cell.opened = true;
  ++opened_;

  if (cell.adj > 0) {
    return;
  }

  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      Update(r + dr, c + dc);
    }
  }
}

void Board::CheckRange(int r, int c) {
  if (r < 0 || r > rows_ - 1 || c < 0 || c > columns_ - 1) {
    throw CommandError("Indices out of range");
  }
}
