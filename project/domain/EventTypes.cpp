#include "EventTypes.hpp"

LessonEvent::LessonEvent(const int id, std::string name, const Date date, std::string room, const bool is_lecture, const Time time) :
Event(id, std::move(name), date), is_lecture_(is_lecture) {
  SetRoom(std::move(room));
  SetTime(time);
}

std::string LessonEvent::GetType() const { return (is_lecture_ ? "L" : "S"); }
bool LessonEvent::HasTime() const { return true; }
TimeInterval LessonEvent::GetInterval() const { return {time_, time_ + Time(85)}; }
std::string LessonEvent::GetRoom() const { return room_; }

bool LessonEvent::SetRoom(std::string room) {
  if (room.empty()) {
    throw ArgError("Аудитория не может быть пустой");
  }
  room_ = std::move(room);
  return true;
}
bool LessonEvent::SetTime(const Time time) {
  if (time < Time(0) || time >= Time(1440)) {
    throw ArgError("Неверное время начала");
  }
  time_ = time;
  return true;
}


ExamEvent::ExamEvent(const int id, std::string name, const Date date) : Event(id, std::move(name), date) {}

std::string ExamEvent::GetType() const { return "E"; }


TaskEvent::TaskEvent(const int id, std::string name, const Date date, const int priority, const bool is_hw) :
Event(id, std::move(name), date), is_hw_(is_hw) {
  SetPriority(priority);
}

std::string TaskEvent::GetType() const { return (is_hw_ ? "HW" : "PT"); }

int TaskEvent::GetPriority() const { return priority_; }
bool TaskEvent::SetPriority(int priority) {
  if (priority < 1 || priority > 3) {
    throw ArgError("Приоритет должен быть в [1,2,3]");
  }
  priority_ = priority;
  return true;
}