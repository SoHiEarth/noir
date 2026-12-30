#ifndef NOIR_APPLICATION_H
#define NOIR_APPLICATION_H

#include <glad/glad.h>
// block
#include <GLFW/glfw3.h>

#include <string>
#include <vector>

namespace noir {
class Application {
  const std::vector<std::string> args_;

 public:
  static void Init();
  static void Run();
  static void Quit();
  explicit Application(const std::vector<std::string>& args) : args_(args) {};
};

}  // namespace noir

#endif  // NOIR_APPLICATION_H
