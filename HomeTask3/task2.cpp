/// concept
/// 1) можно проверять элементы на равенство (first с first, second с second)
/// 2) можно выводить first и second через std::ostream
/// Доп функция класса
/// Swap_parts() - принимает Pair<T, U>, возвращает Pair<U, T> - изначальная пара с поменняными полями first и second
/// Вызов: swap room i или swap course i - выводит свапает room[i] или course[i] соответственно. В случае "плохого" индекса i - error
/// Пример неподходящего типа: std::vector (нет <<) или std::cin (нет ==)


#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <concepts>

bool isInt(const std::string& s) {
  try {
    size_t pos;
    std::stoi(s, &pos);
    return pos == s.size();
  } catch (std::exception&) {
    return false;
  }
}

template <typename T>
concept PrntCmp = requires(T a, T b, std::ostream& os) {
  { a == b } -> std::convertible_to<bool>;
  { os << a } -> std::convertible_to<std::ostream&>;
};

template <PrntCmp T, PrntCmp U>
class Pair {
public:
  Pair(const T& a, const U& b) : first_(a), second_(b) {}

  T GetFirst() const { return first_; }

  U GetSecond() const { return second_; }

  friend std::ostream& operator<<(std::ostream& os, const Pair<T, U>& p) {
    return os << '(' << p.first_ << ", " << p.second_ << ')';
  }

  Pair<U, T> Swap_parts() { return Pair<U, T>(second_, first_); }

private:
  T first_;
  U second_;
};

template <PrntCmp T, PrntCmp U, PrntCmp K, PrntCmp V>
bool operator==(const Pair<T, U>& p1, const Pair<K, V>& p2) {
  return (p1.GetFirst() == p2.GetFirst()) && (p1.GetSecond() == p2.GetSecond());
}


int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::vector<std::string> args;
    std::string word;
    while (in >> word) {
      args.push_back(word);
    }

    if (args.empty()) { continue; }

    if (args[0] == "put") {
      if (args.size() != 4) {
        std::cout << "error" << '\n';
        continue;
      }
      std::string s;
      int n;
      if (args[1] == "room") {
        if (!isInt(args[3])) {
          std::cout << "error" << '\n';
          continue;
        }

        s = args[2];
        n = std::stoi(args[3]);
        room.push_back(Pair<std::string, int> (s, n));
      } else if (args[1] == "course") {
        if (!isInt(args[2])) {
          std::cout << "error" << '\n';
          continue;
        }

        n = std::stoi(args[2]);
        s = args[3];
        course.push_back(Pair<int, std::string> (n, s));
      } else {
        std::cout << "error" << '\n';
      }
    } else if (args[0] == "print") {
      if (args.size() != 2) {
        std::cout << "error" << '\n';
        continue;
      }

      if (args[1] == "room") {
        if (room.empty()) {std::cout << "(empty)"; }

        for (int i = 0; i < room.size(); ++i) {
          if (i > 0) { std::cout << ' '; }
          std::cout << room[i];
        }
        std::cout << '\n';
      } else if (args[1] == "course") {
        if (course.empty()) { std::cout << "(empty)"; }

        for (int i = 0; i < course.size(); ++i) {
          if (i > 0) { std::cout << ' '; }
          std::cout << course[i];
        }
        std::cout << '\n';
      } else {
        std::cout << "error" << '\n';
      }
    } else if (args[0] == "find") {
      if (args.size() != 3) {
        std::cout << "error" << '\n';
        continue;
      }

      if (args[1] != "room") {
        std::cout << "error" << '\n';
        continue;
      }

      std::string name = args[2];
      bool found = false;
      for (auto elem : room) {
        if (elem.GetFirst() == name) {
          std::cout << elem << '\n';
          found = true;
          break;
        }
      }
      if (found == false) { std::cout << "error" << '\n'; }
    } else if (args[0] == "eq") {
      if (args.size() != 4) {
        std::cout << "error" << '\n';
        continue;
      }

      if (!isInt(args[2]) || !isInt(args[3])) {
        std::cout << "error" << '\n';
        continue;
      }

      int i = std::stoi(args[2]);
      int j = std::stoi(args[3]);

      if (args[1] == "room") {
        if (i < 0 || i >= room.size() || j < 0 || j >= room.size()) { std::cout << "error" << '\n'; continue; }

        if (room[i] == room[j]) {
          std::cout << "equal" << '\n';
        } else {
          std::cout << "not equal" << '\n';
        }
      } else if (args[1] == "course") {
        if (i < 0 || i >= course.size() || j < 0 || j >= course.size()) { std::cout << "error" << '\n'; continue; }
        if (course[i] == course[j]) {
          std::cout << "equal" << '\n';
        } else {
          std::cout << "not equal" << '\n';
        }
      } else {
        std::cout << "error" << '\n';
      }
    } else if (args[0] == "swap") {
      if (args.size() != 3 || !isInt(args[2])) {
        std::cout << "error" << '\n';
        continue;
      }

      int i = std::stoi(args[2]);
      if (args[1] == "room") {
        if (i < 0 || i >= room.size()) {std::cout << "error" << '\n'; continue; }

        std::cout << room[i].Swap_parts() << '\n';
      } else if (args[1] == "course") {
        if (i < 0 || i >= course.size()) {std::cout << "error" << '\n'; continue; }
        std::cout << course[i].Swap_parts() << '\n';
      } else {
        std::cout << "error" << '\n';
      }
    } else if (args[0] == "quit") {
      break;
    } else {
      std::cout << "error" << '\n';
    }
  }
}