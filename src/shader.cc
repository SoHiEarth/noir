#include "noir/shader.h"
#include <fstream>
#include <glad/glad.h>
#include <string>

Shader::Shader(std::filesystem::path vertex_path,
               std::filesystem::path fragment_path) {
  std::ifstream vertex_file(vertex_path);
  std::ifstream fragment_file(fragment_path);
  std::string vertex_code((std::istreambuf_iterator<char>(vertex_file)),
                          std::istreambuf_iterator<char>());
  const char *vertex_source = vertex_code.c_str();
  std::string fragment_code((std::istreambuf_iterator<char>(fragment_file)),
                            std::istreambuf_iterator<char>());
  const char *fragment_source = fragment_code.c_str();
  vertex_file.close();
  fragment_file.close();

  unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_shader, 1, &vertex_source, nullptr);
  glCompileShader(vertex_shader);

  unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_shader, 1, &fragment_source, nullptr);
  glCompileShader(fragment_shader);

  id = glCreateProgram();
  glAttachShader(id, vertex_shader);
  glAttachShader(id, fragment_shader);
  glLinkProgram(id);
}
