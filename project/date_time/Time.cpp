#include "Time.hpp"
#include <algorithm>
#include <cctype>


bool Intersects (const TimeInterval& t1, const TimeInterval& t2) {
  return t1.start < t2.end && t2.start < t1.end;
}

bool isInt(const std::string& s) {
  if (s.empty()) {
    return false;
  }

  return std::ranges::all_of(s, [](unsigned char c) { return std::isdigit(c); });
}

Time ParseTime (const std::string& s) {
  if (s.size() != 5 || s[2] != ':') {
    throw ArgError("Время должно быть в формате ЧЧ:ММ");
  }

  if (!isInt(s.substr(0,2)) || !isInt(s.substr(3, 2))) {
    throw ArgError("ЧЧ, ММ должны быть числами");
  }

  int h = {std::stoi(s.substr(0, 2))};
  int m = std::stoi(s.substr(3,2));

  if (h < 0 || h > 23 || m < 0 || m > 59) {
    throw ArgError("Такого времени не существует");
  }

  Time total {60 * h + m};

  return total;
}

std::string FormatTime (Time time) {
  std::chrono::hh_mm_ss hms{time % Time(1440)};

  long long hours = hms.hours().count();
  long long minutes = hms.minutes().count();

  std::string h = (hours < 10 ? "0" : "") + std::to_string(hours);
  std::string m = (minutes < 10 ? "0" : "") + std::to_string(minutes);

  return h + ":" + m;
}
std::string FormatInterval (const TimeInterval& interval) {
  return FormatTime(interval.start) + '-' + FormatTime(interval.end);
}