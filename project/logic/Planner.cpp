#include "Planner.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "Algorithms.hpp"

Planner::Planner(MyStorage& storage) : storage_(storage) {}

void Planner::Load() {
  PlannerData loaded = storage_.Load();
  data_ = std::move(loaded);

  nextId_ = 1;
  for (const auto& item : data_.events.GetItems()) {
    nextId_ = std::max(nextId_, item->GetId() + 1);
  }
}

void Planner::Save() const { storage_.Save(data_); }

int Planner::NextId() const { return nextId_; }

void Planner::Add(std::unique_ptr<Event> event) {
  if (!event) {
    throw ArgError("Пустое событие");
  }

  if (data_.events.Find(event->GetId()) != nullptr) {
    throw ArgError("Дублирующийся id");
  }

  nextId_ = std::max(nextId_, event->GetId() + 1);
  data_.events.Add(std::move(event));
}

void Planner::Remove(int id) {
  if (!data_.events.Remove(id)) {
    throw ArgError("Нет события с таким id");
  }
}

const Event* Planner::Get(int id) const {
  auto found = FilterBy(data_.events.GetItems(),
                        [id](const Event& e) { return e.GetId() == id; });
  return found.empty() ? nullptr : found.front();
}

Event& Planner::GetEvent(int id) {
  Event* event = data_.events.Find(id);
  if (!event) {
    throw ArgError("Нет события с таким id");
  }
  return *event;
}

void Planner::Rename(int id, std::string name) {
  GetEvent(id).SetName(std::move(name));
}

void Planner::ChangeDate(int id, const Date& date) {
  GetEvent(id).SetDate(date);
}

void Planner::ChangeRoom(int id, std::string room) {
  if (!GetEvent(id).SetRoom(std::move(room))) {
    throw ArgError("У этого события нет аудитории");
  }
}

void Planner::ChangeTime(int id, Time start) {
  if (!GetEvent(id).SetTime(start)) {
    throw ArgError("У этого события нет времени");
  }
}

void Planner::ChangePriority(int id, int priority) {
  if (!GetEvent(id).SetPriority(priority)) {
    throw ArgError("У этого события нет приоритета");
  }
}

std::vector<const Event*> Planner::GetLessons(const Date& from, const Date& to,
                                              const std::string& type) const {
  auto result = FilterBy(data_.events.GetItems(), [&](const Event& e) {
    return e.HasTime() && from <= e.GetDate() && e.GetDate() <= to &&
           (type.empty() || e.GetType() == type);
  });

  SortBy(result, [](const Event& a, const Event& b) {
    if (a.GetDate() != b.GetDate()) {
      return a.GetDate() < b.GetDate();
    }
    return a.GetInterval().start < b.GetInterval().start;
  });
  return result;
}

std::vector<const Event*> Planner::GetTasks(const std::string& type,
                                            int priority) const {
  auto result = FilterBy(data_.events.GetItems(), [&](const Event& e) {
    return e.GetPriority() > 0 &&
           (type.empty() || e.GetType() == type) &&
           (priority == 0 || e.GetPriority() == priority);
  });

  SortBy(result, [](const Event& a, const Event& b) {
    if (a.GetDate() != b.GetDate()) {
      return a.GetDate() < b.GetDate();
    }
    return a.GetPriority() > b.GetPriority();
  });
  return result;
}

std::vector<const Event*> Planner::GetExams() const {
  auto result = FilterBy(data_.events.GetItems(),
                         [](const Event& e) { return e.GetType() == "E"; });

  SortBy(result, [](const Event& a, const Event& b) {
    return a.GetDate() < b.GetDate();
  });
  return result;
}

std::vector<const Event*> Planner::FindIntersects(const Date& date,
                                                const TimeInterval& interval,
                                                int ignoreId) const {
  return FilterBy(data_.events.GetItems(), [&](const Event& e) {
    return e.HasTime() && e.GetId() != ignoreId && e.GetDate() == date &&
           Intersects(e.GetInterval(), interval);
  });
}

const Event* Planner::FindDuplicate(const std::string& type,
                                    const std::string& name,
                                    const Date& date) const {
  auto found = FilterBy(data_.events.GetItems(), [&](const Event& e) {
    return e.GetType() == type && e.GetName() == name && e.GetDate() == date;
  });
  return found.empty() ? nullptr : found[0];
}