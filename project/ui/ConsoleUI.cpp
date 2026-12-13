#include "ConsoleUI.hpp"
#include "../domain/EventTypes.hpp"
#include <iostream>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iterator>
#include <memory>
#include <sstream>
#include <utility>
ConsoleUI::ConsoleUI(Planner& planner) : planner_(planner) {}

void ConsoleUI::Run() {
  std::cout << "Введите help для списка команд.\n";

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::vector<std::string> args;
    std::string word;
    while (in >> word) {
      args.push_back(word);
    }

    if (args.empty()) {
      continue;
    }

    if (args[0] == "exit") {
      break;
    }

    try {
      if (args[0] == "help") {
        ShowHelp();
      } else if (args[0] == "add") {
        Add();
      } else if (args[0] == "edit") {
        Edit(args);
      } else if (args[0] == "delete") {
        Delete(args);
      } else if (args[0] == "schedule") {
        ShowSchedule(args);
      } else if (args[0] == "tasks") {
        ShowTasks(args);
      } else if (args[0] == "exams") {
        ShowExams();
      } else {
        throw ArgError("Неизвестная команда, введите help");
      }
    } catch (const std::exception& e) {
      std::cout << "✗ " << e.what() << '\n';
    }

  }
  try {
    planner_.Save();
    std::cout << "Данные сохранены.\n";
  } catch (const std::exception& e) {
    std::cout << "✗ Данные не сохранены: " << e.what() << '\n';
  }
}

void ConsoleUI::ShowHelp() const {
  std::cout <<
      "  add                             добавить событие\n"
      "  edit <id> <поле> <значение>     поле: name, date, time, room, priority\n"
      "  delete <id>                     удалить\n"
      "  schedule day <дата> [L|S]       занятия за день\n"
      "  schedule week <дата> [L|S]      занятия за 7 дней с этой даты\n"
      "  tasks [HW|PT] [1-3]             задания и личные дела (3 самый важный)\n"
      "  exams                           экзамены\n"
      "  help                            список команд\n"
      "  exit                            сохранить и выйти\n"
      "Команды строчными буквами, типы L, S, E, HW, PT прописными.\n"
      "Дата: ДД.ММ.ГГГГ. Время: ЧЧ:ММ.\n";
}
void ConsoleUI::Add() {
  std::string type;
  if (!ReadLine("Тип (L, S, E, HW, PT): ", type)) {
    return;
  }

  if (type != "L" && type != "S" && type != "E" && type != "HW" && type != "PT") {
    std::cout << "✗ Неизвестный тип\n";
    return;
  }

  std::string name;
  Date date;

  if (type == "E") {
    if (!ReadText("Название: ", name) || !ReadDate(date)) {
      return;
    }
    if (planner_.FindDuplicate(type, name, date) != nullptr &&
        !AskYesNo("Такое уже есть. Всё равно добавить? (y/n): ")) {
      return;
        }
    planner_.Add(std::make_unique<ExamEvent>(planner_.NextId(), name, date));
  } else if (type == "HW" || type == "PT") {
    int priority = 0;
    if (!ReadPriority("Приоритет (1-3): ", priority) ||
        !ReadText("Название: ", name) || !ReadDate(date)) {
      return;
        }
    if (planner_.FindDuplicate(type, name, date) != nullptr &&
        !AskYesNo("Такое уже есть. Всё равно добавить? (y/n): ")) {
      return;
        }
    planner_.Add(std::make_unique<TaskEvent>(planner_.NextId(), name, date,
                                             priority, type == "HW"));
  } else {
    std::string room;
    Time start;
    if (!ReadText("Название: ", name) || !ReadText("Аудитория: ", room) ||
        !ReadDate(date) || !ReadTime(start)) {
      return;
        }
    auto lesson = std::make_unique<LessonEvent>(planner_.NextId(), name, date,
                                                room, type == "L", start);
    const auto conflicts = planner_.FindIntersects(date, lesson->GetInterval());
    if (!conflicts.empty()) {
      for (const Event* e : conflicts) {
        std::cout << "! Пересечение: " << FormatInterval(e->GetInterval())
                  << "  " << e->GetName() << '\n';
      }
      if (!AskYesNo("Всё равно добавить? (y/n): ")) {
        return;
      }
    }
    planner_.Add(std::move(lesson));
  }
  std::cout << "✓ Добавлено\n";
}
void ConsoleUI::Edit(const std::vector<std::string>& args) {
  if (args.size() < 4) {
    std::cout << "✗ Надо так: edit <id> <поле> <значение>\n";
    return;
  }
  if (!isInt(args[1])) {
    std::cout << "✗ id должен быть числом\n";
    return;
  }
  const int id = std::stoi(args[1]);
  const Event* event = planner_.Get(id);
  if (event == nullptr) {
    std::cout << "✗ Нет такого id\n";
    return;
  }

  const std::string& field = args[2];
  std::string value = args[3];
  for (std::size_t i = 4; i < args.size(); ++i) {
    value += " " + args[i];
  }

  // true, если пересечений нет или пользователь согласен
  const auto confirm = [this, id](const Date& date, const TimeInterval& interval) {
    const auto conflicts = planner_.FindIntersects(date, interval, id);
    if (conflicts.empty()) {
      return true;
    }
    for (const Event* e : conflicts) {
      std::cout << "! Пересечение: " << FormatInterval(e->GetInterval())
                << "  " << e->GetName() << '\n';
    }
    return AskYesNo("Всё равно изменить? (y/n): ");
  };

  if ((field == "name" || field == "room") && value.find('|') != std::string::npos) {
    std::cout << "✗ Символ | запрещен\n";
    return;
  }

  if (field == "name") {
    planner_.Rename(id, value);
  } else if (field == "room") {
    if (!event->HasTime()) {
      std::cout << "✗ У этого события нет аудитории\n";
      return;
    }
    planner_.ChangeRoom(id, value);
  } else if (field == "priority") {
    if (event->GetPriority() == 0) {
      std::cout << "✗ У этого события нет приоритета\n";
      return;
    }
    if (value != "1" && value != "2" && value != "3") {
      std::cout << "✗ Приоритет должен быть 1, 2 или 3\n";
      return;
    }
    planner_.ChangePriority(id, std::stoi(value));
  } else if (field == "date") {
    const Date date = ParseDate(value);
    if (event->HasTime() && !confirm(date, event->GetInterval())) {
      return;
    }
    planner_.ChangeDate(id, date);
  } else if (field == "time") {
    if (!event->HasTime()) {
      std::cout << "✗ У этого события нет времени\n";
      return;
    }
    const Time start = ParseTime(value);
    const TimeInterval old = event->GetInterval();
    const TimeInterval interval{start, start + (old.end - old.start)};
    if (!confirm(event->GetDate(), interval)) {
      return;
    }
    planner_.ChangeTime(id, start);
  } else {
    std::cout << "✗ Неизвестное поле\n";
    return;
  }
  std::cout << "✓ Изменено\n";
}
void ConsoleUI::Delete(const std::vector<std::string>& args) {
  if (args.size() != 2) {
    std::cout << "✗ Надо так: delete <id>\n";
    return;
  }

  if (!isInt(args[1])) {
    std::cout << "✗ id должен быть числом\n";
    return;
  }
  const int id = std::stoi(args[1]);
  const auto wanted = planner_.Get(id);

  if (wanted != nullptr) {
    planner_.Remove(id);
    std::cout << "✓ Удалено\n";
  } else {
    std::cout << "✗ Нет такого id\n";
  }
}
void ConsoleUI::ShowSchedule(const std::vector<std::string>& args) const {
  if (args.size() < 3 || args.size() > 4 || (args[1] != "day" && args[1] != "week")) {
    std::cout << "✗ Надо так: schedule day|week <date> [L|S]\n";
    return;
  }

  std::string type;
  const Date from = ParseDate(args[2]);

  const std::string& mode = args[1];
  if (args.size() == 4) {
    type = args[3];
    if (type != "L" && type != "S") {
      std::cout << "✗ Надо так: schedule day|week <date> [L|S]\n";
      return;
    }
  }

  const int it = (mode == "day") ? 1 : 7;
  const Date to{std::chrono::sys_days{from} + std::chrono::days{it - 1}};
  const auto lessons = planner_.GetLessons(from, to, type);

  for (int i = 0; i < it; ++i) {
    const Date curr{std::chrono::sys_days{from} + std::chrono::days{i}};

    PrintDay(curr, lessons);
    if (i + 1 < it) {
      std::cout << '\n';
    }
  }
}
void ConsoleUI::ShowTasks(const std::vector<std::string>& args) const {
  if (args.size() > 3) {
    std::cout << "✗ Надо так: tasks [HW|PT] [1-3]\n";
    return;
  }

  std::string type;
  int priority = 0;

  for (size_t i = 1; i < args.size(); ++i) {
    const std::string& word = args[i];
    if ((word == "HW" || word == "PT") && type.empty()) {
      type = word;
    } else if ((word == "1" || word == "2" || word == "3") && priority == 0) {
      priority = std::stoi(word);
    } else {
      std::cout << "✗ Надо так: tasks [HW|PT] [1-3]\n";
      return;
    }
  }

  auto tasks = planner_.GetTasks(type, priority);
  if (tasks.empty()) {
    std::cout << "Ничего не найдено.\n";
    return;
  }

  std::cout << " id  дата        приор.  тип  название\n";
  for (const Event* e : tasks) {
    std::cout << std::right << std::setw(3) << e->GetId() << "  "
              << FormatDate(e->GetDate()) << "  "
              << std::left << std::setw(6) << e->GetPriority() << "  "
              << std::setw(3) << e->GetType() << "  "
              << std::right << e->GetName() << '\n';
  }
}
void ConsoleUI::ShowExams() const {
  auto exams = planner_.GetExams();

  if (exams.empty()) {
    std::cout << "Ничего не найдено.\n";
    return;
  }

  std::cout << " id  дата        название\n";
  for (const Event* e : exams) {
    std::cout << std::right << std::setw(3) << e->GetId() << "  "
              << FormatDate(e->GetDate()) << "  "
              << e->GetName() << '\n';
  }
}

void ConsoleUI::PrintDay(const Date& date, const std::vector<const Event*>& lessons) const {
  static const std::string days[7] = {"Воскресенье","Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота"};
  const unsigned day = std::chrono::weekday{std::chrono::sys_days{date}}.c_encoding();

  std::cout << FormatDate(date) << ", " << days[day] << '\n';

  std::vector<const Event*> today;
  std::copy_if(lessons.begin(), lessons.end(), std::back_inserter(today),
         [date](const Event* e) { return e->GetDate() == date; });
  if (today.empty()) {
    std::cout << " Занятий нет\n";
    return;
  }

  std::cout << " id  время        тип  аудитория  название\n";
  for (const Event* e : today) {
    std::cout << std::right << std::setw(3) << e->GetId() << "  "
              << FormatInterval(e->GetInterval()) << "  "
              << std::left << std::setw(3) << e->GetType() << std::right << "  "
              << e->GetRoom() << "  " << e->GetName() << '\n';
  }
}

bool ConsoleUI::ReadLine(const std::string& text, std::string& out) {
  std::cout << text;
  return static_cast<bool>(std::getline(std::cin, out));
}
bool ConsoleUI::ReadDate(Date& out) {
  std::string line;
  while (ReadLine("Дата (ДД.ММ.ГГГГ): ", line)) {
    try {
      out = ParseDate(line);
      return true;
    } catch (const std::exception& e) {
      std::cout << "✗ " << e.what() << '\n';
    }
  }
  return false;
}
bool ConsoleUI::ReadTime(Time& out) {
  std::string line;
  while (ReadLine("Начало (ЧЧ:ММ): ", line)) {
    try {
      out = ParseTime(line);
      return true;
    } catch (const std::exception& e) {
      std::cout << "✗ " << e.what() << '\n';
    }
  }
  return false;
}
bool ConsoleUI::ReadText(const std::string& text, std::string& out) {
  std::string line;
  while (ReadLine(text, line)) {
    if (line.empty()) {
      std::cout << "✗ Пустая строка\n";
    } else if (line.find('|') != std::string::npos) {
      std::cout << "✗ Символ | запрещен\n";
    } else {
      out = line;
      return true;
    }
  }
  return false;
}
bool ConsoleUI::ReadPriority(const std::string& text, int& out) {
  std::string line;
  while (ReadLine(text, line)) {
    if (line != "1" && line != "2" && line != "3") {
      std::cout << "✗ Приоритет должен быть в [1,2,3]\n";
    } else {
      out = std::stoi(line);
      return true;
    }
  }
  return false;
}
bool ConsoleUI::AskYesNo(const std::string& text) {
  std::string line;
  while (ReadLine(text, line)) {
    if (line == "y") {
      return true;
    }
    if (line == "n") {
      return false;
    }
    std::cout << "✗ Введите y/n\n";
  }
  return false;
}