#pragma once

#include <chrono>
#include <stdexcept>
#include <string>

using ArgError = std::invalid_argument;
using Time = std::chrono::minutes;

struct TimeInterval {
  Time start;
  Time end;
};

bool Intersects (const TimeInterval& t1, const TimeInterval& t2);

bool isInt (const std::string& s);

Time ParseTime (const std::string& s);

std::string FormatTime (Time time);

std::string FormatInterval (const TimeInterval& interval);

