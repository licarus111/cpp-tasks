#pragma once
#include <algorithm>
#include <memory>
#include <vector>

template <typename T>
class Repository final {
public:
  void Add (std::unique_ptr<T> item) { items_.push_back(std::move(item)); }

  bool Remove (int id) {
    return std::erase_if(items_, [id](const auto& item) {
      return item->GetId() == id;
    }) > 0;
  }

  T* Find (int id) {
    auto it = std::find_if(items_.begin(), items_.end(),
      [id](const std::unique_ptr<T>& e) {
                return e->GetId() == id;
           });
    if (it != items_.end()) {
      return it->get();
    }
    return nullptr;
  }

  const std::vector<std::unique_ptr<T>>& GetItems() const { return items_; }

private:
  std::vector<std::unique_ptr<T>> items_;
};
