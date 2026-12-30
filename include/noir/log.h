#ifndef NOIR_LOG_H
#define NOIR_LOG_H

#include <string_view>

namespace noir {
enum LogLevel {
  INFO = 0,
  WARNING = 1,
  ERROR = 2,
};

void Log(LogLevel level, std::string_view message);
} // namespace noir

#endif // NOIR_LOG_H
