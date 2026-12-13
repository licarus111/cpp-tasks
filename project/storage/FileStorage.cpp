#include "FileStorage.hpp"
#include "../date_time/Date.hpp"
#include "../domain/EventTypes.hpp"
#include <string>
#include <fstream>
#include <filesystem>
#include <unordered_set>
#include <sstream>
#include <stdexcept>

using RE = std::runtime_error;
FileStorage::FileStorage(std::string path) : path_(std::move(path)) {}

PlannerData FileStorage::Load() {
  PlannerData ans;

  if (!std::filesystem::exists(path_)) {
    return ans;
  }

  std::ifstream in(path_);
  if (!in) {
    throw RE("Не удалось открыть файл для чтения");
  }

  std::unordered_set<int> seenIds;
  std::string line;

  while (std::getline(in, line)) {
    if (line.empty()) {
      continue;
    }

    auto event = ParseEvent(Split(line));
    if (!seenIds.insert(event->GetId()).second) {
      throw ArgError("Дублирующийся id");
    }
    ans.events.Add(std::move(event));
  }
  return ans;
}
void FileStorage::Save(const PlannerData& data) {
  std::vector<std::string> lines;
  for (const auto& item : data.events.GetItems()) {
    lines.push_back(FormatEvent(*item));
  }

  const std::string tmpPath = path_ + ".tmp";
  {
    std::ofstream out(tmpPath);
    if (!out) {
      throw RE("Не удалось открыть файл для записи");
    }

    for (const auto& line : lines) {
      out << line << '\n';
    }

    out.flush();
    if (!out) {
      throw RE("Ошибка записи");
    }
  }

  std::filesystem::rename(tmpPath, path_);
}

std::string FileStorage::FormatEvent(const Event& e) {
  std::string ans(e.GetType() + '|' + std::to_string(e.GetId()) + '|' +
        e.GetName() + '|' + FormatDate(e.GetDate()));

  if (e.GetType() == "L" || e.GetType() == "S") {
    ans = ans + '|' + e.GetRoom() + '|' +
          FormatTime(e.GetInterval().start);
  } else if (e.GetType() != "E") {
    ans = ans + '|' + std::to_string(e.GetPriority());
  }

  return ans;
}
std::vector<std::string> FileStorage::Split(const std::string& line) {
  std::vector<std::string> ans;
  std::stringstream stream(line);
  std::string elem;
  while (std::getline(stream, elem, '|')) {
    ans.push_back(elem);
  }
  return ans;
}
std::unique_ptr<Event> FileStorage::ParseEvent(const std::vector<std::string>& fields) {
  if (fields.empty()) {
    throw ArgError("Некорректный ввод");
  }

  if (fields[0] == "L" || fields[0] == "S") {
    if (fields.size() != 6 || !isInt(fields[1])) {
      throw ArgError("Некорректный ввод занятия");
    }
    return std::make_unique<LessonEvent>(std::stoi(fields[1]), fields[2], ParseDate(fields[3]),
                                    fields[4], fields[0] == "L", ParseTime(fields[5]));
  }

  if (fields[0] == "E") {
    if (fields.size() != 4 || !isInt(fields[1])) {
      throw ArgError("Некорректный ввод экзамена");
    }
    return std::make_unique<ExamEvent>(std::stoi(fields[1]), fields[2], ParseDate(fields[3]));
  }
  if (fields[0] == "HW" || fields[0] == "PT") {
    if (fields.size() != 5 || !isInt(fields[1]) || !isInt(fields[4])) {
      throw ArgError("Некорректный ввод задачи");
    }
    return std::make_unique<TaskEvent>(std::stoi(fields[1]), fields[2], ParseDate(fields[3]),
                                std::stoi(fields[4]), fields[0] == "HW");
  }

  throw ArgError("Неизвестный тип события");
}