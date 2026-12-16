#include <iostream>
#include <functional>

using BinOp = std::function<int(int, int)>;

BinOp Add() { return [](int x, int y){ return x + y; }; }
BinOp Div() { return [](int x, int y) { return x / y; }; }

int main() {
  BinOp add = Add();
  BinOp div = Div();
  std::cout << add(2, 3);
  std::cout << div(10, 5);
  return 0;
}