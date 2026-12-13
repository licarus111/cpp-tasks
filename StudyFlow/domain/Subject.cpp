#include "Subject.hpp"
#include <stdexcept>

using ArgError = std::invalid_argument;

Subject::Subject(int id, std::string name, std::string teacher) : id_(id) {
  SetName(std::move(name));
  SetTeacher(std::move(teacher));
}

int Subject::GetId() const { return id_; }
const std::string& Subject::GetName() const { return name_; }
const std::string& Subject::GetTeacher() const { return teacher_; }

void Subject::SetName(std::string name) {
  if (name.empty()) {
    throw ArgError("Empty name");
  }
  name_ = std::move(name);
}

void Subject::SetTeacher(std::string teacher) {
  teacher_ = std::move(teacher);
}