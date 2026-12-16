#include <iostream>
#include <functional>
#include <stdexcept>

using BinOp = std::function<int(int, int)>;

BinOp Add() { return [](int x, int y){ return x + y; }; }
BinOp Div() { return [](int x, int y) { return x / y; }; }

BinOp SafeDiv(const BinOp& op) {
  return [op](int x, int y) {
    if (y == 0) {
      throw std::invalid_argument("Error: divide by zero");
    }
    return op(x, y);
  };
}

int main() {
  BinOp add = Add();
  BinOp div = Div();
  BinOp safe_div = SafeDiv(div);
  std::cout << add(2, 3) << '\n';
  std::cout << div(10, 5) << '\n';
  std::cout << safe_div(10, 1) << '\n';

  // div(10, 0) - деление на 0 это UB, оно не выбрасывает ошибку - небезопасно

  try {
    std::cout << safe_div (10, 0) << '\n';
  } catch (const std::exception& e) {         /// ловим и корректно обрабатываем ошибку
    std::cout << e.what() << '\n';
  }

  return 0;
}
