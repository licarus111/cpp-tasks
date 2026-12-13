#include <iostream>
#include "logic/Planner.hpp"
#include "storage/FileStorage.hpp"
#include "ui/ConsoleUI.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif

  FileStorage storage("data.txt");
  Planner planner{storage};

  try {
    planner.Load();
  } catch (const std::exception& e) {
    std::cout << "Ошибка загрузки: " << e.what() << '\n';
    return -1;
  }

  ConsoleUI ui(planner);
  ui.Run();
  return 0;
}