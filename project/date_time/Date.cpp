#include "Date.hpp"
#include "Time.hpp"
#include <stdexcept>

Date ParseDate (const std::string& s) {
  if (s.size() != 10) {
    throw std::invalid_argument("Дата должна быть в формате ДД.ММ.ГГГГ");
  }

  if (!isInt(s.substr(0, 2)) || !isInt(s.substr(3, 2)) || !isInt(s.substr(6, 4))) {
    throw std::invalid_argument("ДД, ММ, ГГГГ должны быть числами");
  }

  if (s[2] != '.' || s[5] != '.') {
    throw std::invalid_argument("Неверные разделители, дата должна быть ДД.ММ.ГГГГ");
  }

  int day = std::stoi(s.substr(0,2));
  int month = std::stoi(s.substr(3, 2));
  int year = std::stoi(s.substr(6, 4));

  Date parsed {
    std::chrono::year(year),
    std::chrono::month(month),
    std::chrono::day(day)
  };

  if (!parsed.ok()) {
    throw std::invalid_argument("Такой даты не существует");
  }

  return parsed;
}

std::string FormatDate (Date date) {
  int year = static_cast<int>(date.year());
  unsigned month = static_cast<unsigned>(date.month());
  unsigned day = static_cast<unsigned>(date.day());

  std::string y = std::to_string(year);
  std::string m = (month < 10 ? "0" : "") + std::to_string(month);
  std::string d = (day < 10 ? "0" : "") + std::to_string(day);

  return d + '.' + m + '.' + y;

}