/// Своя команда: filter_priority - оставляет только заявки с priority >= p
/// Вызов: filter_priority p
/// Реализация: лямбда с захватом p

#include <algorithm>
#include <vector>
#include <functional>
#include <iostream>
#include <string>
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

struct Request {
  int id;
  int course;
  int priority;
};

std::ostream& operator<<(std::ostream& os, const Request& r) {
  return os << r.id << ':' << r.course << ':' << r.priority;
}

class IsCourse {
public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& r) const{
    return r.course == course_;
  }
private:
  int course_;
};

void ApplyFilter(std::vector<Request>& reqs, std::function<bool(const Request&)> keep) {
  std::erase_if(reqs, [&keep](const Request& r) {
    return !keep(r);
  });
}

int main() {
  std::vector<Request> reqs;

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

    if (args[0] == "add") {
      if (args.size()  != 4) {
        std::cout << "error\n";
        continue;
      }

      if (!isInt(args[1]) || !isInt(args[2]) || !isInt(args[3])) {
        std::cout << "error\n";
        continue;
      }
      int id = std::stoi(args[1]);
      int course = std::stoi(args[2]);
      int priority = std::stoi(args[3]);
      reqs.push_back(Request(id, course, priority));
    } else if (args[0] == "print") {
      if (args.size() != 1) {
        std::cout << "error\n";
        continue;
      }

      if (reqs.empty()) {
        std::cout << "(empty)\n";
      } else {
        for (size_t i = 0; i < reqs.size(); ++i) {
          if (i > 0) { std::cout << ' '; }

          std::cout << reqs[i];
        }
        std::cout << '\n';
      }
    } else if (args[0] == "filter_course") {
      if (args.size() != 2 || !isInt(args[1])) {
        std::cout << "error\n";
        continue;
      }

      int c = std::stoi(args[1]);

      ApplyFilter(reqs, IsCourse(c));
    } else if (args[0] == "sort_priority") {
      if (args.size() != 1) {
        std::cout << "error\n";
        continue;
      }

      std::sort(reqs.begin(), reqs.end(), [](const Request &r1, const Request &r2) {return r1.priority > r2.priority;
    });
    } else if (args[0] == "filter_priority") {
      if (args.size() != 2 || !isInt(args[1])) {
        std::cout << "error\n";
        continue;
      }

      int p = std::stoi(args[1]);

      ApplyFilter(reqs, [p](const Request& r) { return r.priority >= p;});
    } else if (args[0] == "quit") {
      break;
    } else {
      std::cout << "error\n";
    }
  }
}