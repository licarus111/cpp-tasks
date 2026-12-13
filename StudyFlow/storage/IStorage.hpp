#pragma once

#include "../logic/Repository.hpp"
#include "../domain/Event.hpp"

struct PlannerData {
  Repository<Event> events;
};

class MyStorage {
public:
  MyStorage() = default;
  virtual ~MyStorage() = default;
  MyStorage(const MyStorage&) = delete;
  MyStorage& operator=(const MyStorage&) = delete;
  MyStorage(MyStorage&&) = delete;
  MyStorage& operator=(MyStorage&&) = delete;

  virtual PlannerData Load() = 0;
  virtual void Save(const PlannerData& data) = 0;
};

