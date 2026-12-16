#include <iostream>
#include "Board.hpp"

struct Mode {
  int rows;
  int columns;
  int mines;
};

void PrintLose() {
  std::cout << R"art(
         \  |  /
       '. \ | / .'
    ----- BOOM!! -----
       .' / | \ '.
         /  |  \

          x___x
         /  ~  \
   NOOB, you lost.
)art";
}

void PrintWin() {
  std::cout << R"art(
      ___________
     '._==_==_=_.'
     .-\:      /-.
    | (|:.     |) |
     '-|:.     |-'
       \::.    /
        '::. .'
          ) (
        _.' '._
       '-------'
   YOU WIN, SAPER!
)art";
}

int main() {
  Mode mode{};

  std::cout << "=========== SAPER ===========\n"
            << "1 - Beginner      9x9,   10 mines\n"
            << "2 - Intermediate  16x16, 40 mines\n"
            << "3 - Expert        30x16, 99 mines\n";

  while (mode.rows == 0) {
    int choice = 0;

    std::cout << "\nChoose mode: ";
    if (!(std::cin >> choice)) {
      return 0;
    }
    if (choice == 1) {
      mode = {9, 9, 10};
    } else if (choice == 2) {
      mode = {16, 16, 40};
    } else if (choice == 3) {
      mode = {16, 30, 99};
    } else {
      std::cout << "Enter 1, 2 or 3\n";
    }
  }

  Board board(mode.rows, mode.columns, mode.mines);
  std::cout << "\no ROW COL  - open a cell\n"
            << "f ROW COL  - set / remove a flag\n"
            << "q          - quit\n";

  bool first_move = true;

  while (true) {
    std::cout << "\nMines left: " << mode.mines - board.GetFlagged() << "\n\n";
    board.Print();
    std::cout << "\n> ";

    try {
      char cmd;
      int r;
      int c;
      if (!(std::cin >> cmd)) {
        break;
      }

      if (cmd == 'q') {
        break;
      }

      if (cmd != 'o' && cmd != 'f' || !(std::cin >> r >> c)) {
        throw CommandError("Example: <o|f> <r> <c>");
      }
      --r;
      --c;

      if (cmd == 'f') {
        board.Flag(r, c);
        continue;
      }
      if (first_move) {
        board.SetMines(mode.mines, r, c);
        first_move = false;
      }
      if (!board.Open(r, c)) {
        board.Print();
        PrintLose();
        break;
      }
      if (board.CheckWin()) {
        board.Print();
        PrintWin();
        break;
      }
    } catch (const std::exception& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}
