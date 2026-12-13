#pragma once

#include "Repository.hpp"
#include "../domain/Event.hpp"
#include "../storage/IStorage.hpp"

class Planner final {
public:
  explicit Planner(MyStorage& storage);

  void Load();
  void Save() const;

  int NextId() const;

  void Add(std::unique_ptr<Event> event);
  void Remove(int id);
  const Event* Get(int id) const;

  void Rename(int id, std::string name);
  void ChangeDate(int id, const Date& date);
  void ChangeRoom(int id, std::string room);
  void ChangeTime(int id, Time start);
  void ChangePriority(int id, int priority);

  std::vector<const Event*> GetLessons(const Date& from, const Date& to,
                                        const std::string& type = "") const;

  std::vector<const Event*> GetTasks(const std::string& type = "",
                                     int priority = 0) const;

  std::vector<const Event*> GetExams() const;

  std::vector<const Event*> FindIntersects(const Date& date, const TimeInterval& interval,
                                         int ignoreId = 0) const;

  const Event* FindDuplicate(const std::string& type, const std::string& name,
                             const Date& date) const;

private:
  Event& GetEvent(int id);

  MyStorage& storage_;
  PlannerData data_;
  int nextId_ = 1;
};