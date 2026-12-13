#include "Event.hpp"

Event::Event(int id, std::string name, const Date& date) {
  if (id <= 0) {
    throw ArgError("Id должен быть положительным");
  }
  id_ = id;
  SetName(std::move(name));
  SetDate(date);
}

bool Event::HasTime() const { return false; }
TimeInterval Event::GetInterval() const { return {Time(0), Time(0)}; }
int Event::GetPriority() const { return 0; }
std::string Event::GetRoom() const { return ""; }

int Event::GetId() const { return id_; }
const std::string& Event::GetName() const { return name_; }
Date Event::GetDate() const { return date_; }

bool Event::SetRoom(std::string) { return false; }
bool Event::SetTime(Time) { return false; }
bool Event::SetPriority(int) { return false; }

void Event::SetName(std::string name) {
  if (name.empty()) {
    throw ArgError("Имя не может быть пустым");
  }
  name_ = std::move(name);
}
void Event::SetDate(const Date& date) {
  if (!date.ok()) {
    throw ArgError("Такой даты не существует");
  }
  date_ = date;
}