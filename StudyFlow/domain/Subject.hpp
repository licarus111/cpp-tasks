#pragma once
#include <string>

class Subject final {
public:
  Subject(int id, std::string name, std::string teacher);

  int GetId() const;
  const std::string& GetName() const;
  const std::string& GetTeacher() const;

  void SetName(std::string name);

  void SetTeacher(std::string teacher);
  
private:
  int id_;
  std::string name_;
  std::string teacher_;
};
