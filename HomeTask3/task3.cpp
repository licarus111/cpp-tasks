/// При (move a a) мы побадем в ветку &moved == this и вернем *this. Содержимое не поменяется.

#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <vector>

class Draft {
public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& copy) {
    capacity_ = copy.capacity_;
    size_ = copy.size_;
    data_ = (capacity_ == 0) ? nullptr : new char[capacity_];
    for (size_t i = 0; i < size_; ++i) {
      data_[i] = copy.data_[i];
    }
  }

  Draft& operator=(const Draft& copy) {
    if (&copy != this) {
      Draft other{copy};
      Swap(other);
    }
    return *this;
  }

  Draft(Draft&& moved) noexcept {
    size_ = moved.size_;
    data_ = moved.data_;
    capacity_ = moved.capacity_;
    moved.data_ = nullptr;
    moved.size_ = 0;
    moved.capacity_ = 0;
  }

  Draft& operator=(Draft&& moved) noexcept{
    if (&moved != this) {
      Draft other{std::move(moved)};
      Swap(other);
    }
    return *this;
  }

  void Append(const std::string& s) {
    if (s.empty()) { return; }

    size_t len = s.size();
    if (size_ + len > capacity_) {
      size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
      while (new_cap < size_ + len) {
        new_cap *= 2;
      }

      char* new_data = new char[new_cap];
      for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
      }

      delete[] data_;
      data_ = new_data;
      capacity_ = new_cap;
    }

    for (size_t i = 0; i < len; ++i) {
      data_[size_ + i] = s[i];
    }
    size_ += len;
  }

  void Append(const char* s) {
    if (s != nullptr) { Append(std::string(s)); }
  }

  void Clear() noexcept {
    size_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size_ == 0) {
      return os << "(empty)";
    }
    for (int i = 0; i < d.size_; ++i) {
      os << d.data_[i];
    }
    return os;

  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  char* GetData() const { return data_; }
  size_t GetSize() const { return size_; }
  size_t GetCap() const { return capacity_; }

private:
  char* data_ {};
  size_t size_ {};
  size_t capacity_ {};
};


int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::vector<std::string> args;
    std::string word;
    while (in >> word) {
      args.push_back(word);
    }

    if (args.empty()) {
      std::cout << "error" << '\n';
      continue;
    }

    if (args[0] == "new") {
      if (args.size() != 2) {
        std::cout << "error" << '\n';
        continue;
      }

      drafts[args[1]] = Draft{};
    } else if (args[0] == "append") {
      if (args.size() != 3) {
        std::cout << "error\n";
        continue;
      }

      if (!drafts.contains(args[1])) {
        std::cout << "error\n";
        continue;
      }

      drafts[args[1]].Append(args[2]);
    } else if (args[0] == "copy") {
      if (args.size() != 3) {
        std::cout << "error\n";
        continue;
      }

      if (!drafts.contains(args[1]) || !drafts.contains(args[2])) {
        std::cout << "error\n";
        continue;
      }

      drafts[args[1]] = drafts[args[2]];
    } else if (args[0] == "move") {
      if (args.size() != 3) {
        std::cout << "error\n";
        continue;
      }

      if (!drafts.contains(args[1]) || !drafts.contains(args[2])) {
        std::cout << "error\n";
        continue;
      }

      drafts[args[1]] = std::move(drafts[args[2]]);
    } else if (args[0] == "show") {
      if (args.size() != 2) {
        std::cout << "error\n";
        continue;
      }

      if (!drafts.contains(args[1])) {
        std::cout << "error\n";
        continue;
      }

      std::cout << drafts[args[1]] << '\n';
    } else if (args[0] == "quit") {
      break;
    } else {
      std::cout << "error\n";
    }
  }
}