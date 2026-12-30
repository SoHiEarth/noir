#ifndef NOIR_TEXTURE_H
#define NOIR_TEXTURE_H

#include <filesystem>

struct Texture {
  unsigned int id;
  int width;
  int height;
  int channels;
  Texture(std::filesystem::path path);
};

#endif // NOIR_TEXTURE_H
