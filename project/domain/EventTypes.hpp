#pragma once
#include "Event.hpp"
#include <utility>

class LessonEvent final : public Event {
public:
  LessonEvent(int id, std::string name, Date date, std::string room, bool is_lecture, Time time);

  std::string GetType() const override;
  bool HasTime() const override;
  TimeInterval GetInterval() const override;
  std::string GetRoom() const override;

  bool SetRoom(std::string room) override;
  bool SetTime(Time time) override;

private:
  std::string room_;
  bool is_lecture_;
  Time time_;
};

class ExamEvent final : public Event {
public:
  ExamEvent(int id, std::string name, Date date);

  std::string GetType() const override;
};

class TaskEvent final : public Event {
public:
  TaskEvent(int id, std::string name, Date date, int priority, bool is_hw);

  std::string GetType() const override;

  int GetPriority() const override;
  bool SetPriority(int priority) override;
private:
  bool is_hw_;
  int priority_;
};

