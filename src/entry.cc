#include "noir/application.h"
#include "noir/log.h"
#include <format>
#include <vector>

int main(int argc, char **argv) {
  noir::Application app(std::vector<std::string>(argv, argv + argc));
  try {
    app.Init();
    app.Run();
  } catch (const std::exception &e) {
    noir::Log(noir::ERROR, std::format("Exception: {}", e.what()));
  }
  try {
    app.Quit();
  } catch (const std::exception &e) {
    noir::Log(noir::ERROR, std::format("Exception: {}", e.what()));
  }
  return 0;
}
