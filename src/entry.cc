#include <format>
#include <vector>

#include "ion/log.h"
#include "noir/application.h"

int main(int argc, char** argv) {
  noir::Application app(std::vector<std::string>(argv, argv + argc));
  try {
    noir::Application::Init();
    noir::Application::Run();
  } catch (const std::exception& e) {
    ion::log::Info(std::format("Exception: {}", e.what()));
  }
  try {
    noir::Application::Quit();
  } catch (const std::exception& e) {
    ion::log::Info(std::format("Exception: {}", e.what()));
  }
  return 0;
}
