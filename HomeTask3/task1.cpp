/// avg - выводит средний балл по всем работам, находящимся в журнале

#include <exception>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>

bool isInt(const std::string& s) {
  try {
    size_t pos;
    std::stoi(s, &pos);
    return pos == s.size();
  } catch (std::exception&) {
    return false;
  }
}


class LabError : public std::exception {
public:
  explicit LabError(const std::string& msg) : msg_(msg) {}

  const char* what() const noexcept override { return msg_.c_str(); }
private:
  std::string msg_;
};

class ParseError : public LabError {
public:
  ParseError() : LabError("unknown command") {}
};

class RangeError : public LabError {
public:
  RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
public:
  StateError() : LabError("nothing to undo") {}
};


int main() {
  std::vector<std::pair<int, int>> lst;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::vector<std::string> args;
    std::string word;
    while (in >> word) {
      args.push_back(word);
    }

    if (args.empty()) {
      continue;
    }

    try {
      if (args[0] == "add") {
        if (args.size() != 3) { throw ParseError(); }

        if (!isInt(args[1]) || !isInt(args[2])) { throw ParseError(); }

        int id = std::stoi(args[1]);
        int score = std::stoi(args[2]);

        if (score < 0 or score > 10) { throw RangeError(); }

        lst.push_back(std::pair<int, int>(id, score));
      } else if (args[0] == "undo") {
        if (args.size() > 1) { throw ParseError(); }

        if (lst.empty()) { throw StateError(); }

        lst.pop_back();
      } else if (args[0] == "list") {
        if (args.size() > 1) { throw ParseError(); }

        if (lst.empty()) {
          std::cout << "(empty)" << '\n';
        } else {
          for (int i = 0; i < lst.size(); ++i) {
            if (i > 0) { std::cout << ' '; }
            std::cout << lst[i].first << ':' << lst[i].second;
          }
          std::cout << '\n';
        }
      } else if (args[0] == "stop") {
        if (args.size() > 1) { throw ParseError(); }

        break;
      } else if (args[0] == "avg") {
        if (args.size() > 1) { throw ParseError(); }

        if (lst.empty()) {
          std::cout << "(empty)" << '\n';
        } else {
          double sum = 0;
          int num = 0;
          for (auto elem : lst) {
            sum += elem.second;
            num += 1;
          }
          std::cout << sum / num << '\n';
        }
      } else {
        throw ParseError();
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}