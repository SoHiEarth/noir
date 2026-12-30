#include "noir/log.h"
#include <fmt/color.h>
#include <fmt/core.h>

void noir::Log(LogLevel level, std::string_view message) {
  switch (level) {
  case INFO:
    fmt::print(fmt::fg(fmt::color::green), "[INFO] {}\n", message);
    break;
  case WARNING:
    fmt::print(fmt::fg(fmt::color::yellow), "[WARNING] {}\n", message);
    break;
  case ERROR:
    fmt::print(fmt::fg(fmt::color::red), "[ERROR] {}\n", message);
    break;
  }
}
