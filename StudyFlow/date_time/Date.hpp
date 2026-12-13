#pragma once

#include <chrono>
#include <string>

using Date = std::chrono::year_month_day;

Date ParseDate (const std::string& s);

std::string FormatDate (Date date);

