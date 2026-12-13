#pragma once

#include <algorithm>
#include <memory>
#include <vector>

template <typename T, typename Pred>
std::vector<const T*> FilterBy(const std::vector<std::unique_ptr<T>>& items, Pred pred) {
  std::vector<const T*> result;
  for (const auto& item : items) {
    if (pred(*item)) {
      result.push_back(item.get());
    }
  }
  return result;
}

template <typename T, typename Comp>
void SortBy(std::vector<const T*>& items, Comp comp) {
  std::sort(items.begin(), items.end(), [&comp] (const T* a, const T* b) { return comp(*a, *b); });
}