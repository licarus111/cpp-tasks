#include <iostream>
#include <functional>
#include <stdexcept>

using BinOp = std::function<int(int, int)>;

/// Стратегии реализации бинарной операции
BinOp Add() { return [](int x, int y){ return x + y; }; }
BinOp Div() { return [](int x, int y) { return x / y; }; }

/// Декоратор безопасного деления
BinOp SafeDiv(const BinOp& op) {
  return [op](int x, int y) {
    if (y == 0) {
      throw std::invalid_argument("Error: divide by zero");
    }
    return op(x, y);
  };
}

/// Общий метод использования
void Run(const BinOp& op, int x, int y) {
  std::cout << op(x, y) << '\n';
}

int main() {
  BinOp add = Add();
  BinOp div = Div();
  BinOp safe_div = SafeDiv(div);
  Run(add, 2, 3);
  Run(div, 10, 5);
  Run(safe_div, 10, 2);

  // div(10, 0) - деление на ноль это UB, оно не выбрасывает ошибку - небезопасно

  try {
    Run(safe_div, 10, 0);
  } catch (const std::exception& e) {         /// ловим и корректно обрабатываем ошибку
    std::cout << e.what() << '\n';
  }

  return 0;
}
