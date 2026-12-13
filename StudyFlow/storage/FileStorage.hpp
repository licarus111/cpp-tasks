#pragma once
#include "IStorage.hpp"
#include "../domain/Event.hpp"

class FileStorage final : public MyStorage {
public:
  FileStorage(std::string path);

  PlannerData Load() override;
  void Save(const PlannerData& data) override;

private:
  std::string path_;

  static std::string FormatEvent(const Event& e);
  static std::vector<std::string> Split(const std::string& line);
  static std::unique_ptr<Event> ParseEvent(const std::vector<std::string>& fields);
};


