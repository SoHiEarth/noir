#ifndef NOIR_APPLICATION_H
#define NOIR_APPLICATION_H

#include <glad/glad.h>
// block
#include <GLFW/glfw3.h>
#include <vector>

namespace noir {
class Application {
  GLFWwindow *window;
  const std::vector<std::string> args;

public:
  void Init();
  void Run();
  void Quit();
  Application(const std::vector<std::string> &args)
      : args(args), window(nullptr) {};
};

} // namespace noir

#endif // NOIR_APPLICATION_H
