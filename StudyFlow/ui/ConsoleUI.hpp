#pragma once

#include <string>
#include <vector>

#include "../logic/Planner.hpp"

class ConsoleUI final {
public:
  ConsoleUI(Planner& planner);

  void Run();

private:
  void ShowHelp() const;
  void Add();
  void Edit(const std::vector<std::string>& args);
  void Delete(const std::vector<std::string>& args);
  void ShowSchedule(const std::vector<std::string>& args) const;
  void ShowTasks(const std::vector<std::string>& args) const;
  void ShowExams() const;

  void PrintDay(const Date& date, const std::vector<const Event*>& lessons) const;

  static bool ReadLine(const std::string& text, std::string& out);
  static bool ReadDate(Date& out);
  static bool ReadTime(Time& out);
  static bool ReadText(const std::string& text, std::string& out);
  static bool ReadPriority(const std::string& text, int& out);
  static bool AskYesNo(const std::string& text);

  Planner& planner_;
};
