#pragma once
#include <string>
#include "../date_time/Time.hpp"
#include "../date_time/Date.hpp"
#include <utility>

class Event {
public:

  Event(int id, std::string name, const Date& date);

  virtual ~Event() = default;
  Event(const Event&) = delete;
  Event& operator=(const Event&) = delete;
  Event(Event&&) = delete;
  Event& operator=(Event&&) = delete;

  virtual std::string GetType() const = 0;
  virtual bool HasTime() const;
  virtual TimeInterval GetInterval() const;
  virtual int GetPriority() const;
  virtual std::string GetRoom() const;


  int GetId() const;
  const std::string& GetName() const;
  Date GetDate() const;

  virtual bool SetRoom(std::string);
  virtual bool SetTime(Time);
  virtual bool SetPriority(int);

  void SetName(std::string name);
  void SetDate(const Date& date);

private:

  int id_;
  std::string name_;
  Date date_;
};
