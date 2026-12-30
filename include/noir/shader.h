#ifndef NOIR_SHADER_H
#define NOIR_SHADER_H

#include <filesystem>

struct Shader {
  unsigned int id;
  unsigned int vertex;
  unsigned int fragment;
  Shader(std::filesystem::path vertex_path,
         std::filesystem::path fragment_path);
  ~Shader();
};

#endif // NOIR_SHADER_H
