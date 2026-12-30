#ifndef NOIR_ASSETS_H
#define NOIR_ASSETS_H

#include <filesystem>
#include <vector>

namespace noir {

struct Asset {
  std::string name;
  std::filesystem::path path;
};

struct AssetPack {
  std::filesystem::path path;
  std::vector<Asset> assets;

  std::filesystem::path GetPath(const std::string &id) const {
    for (const auto &asset : assets) {
      if (asset.name == id) {
        return asset.path;
      }
    }
    throw std::runtime_error("Asset not found: " + id);
  }
};

AssetPack LoadAssets(const std::filesystem::path &directory);
void DumpAssets(const AssetPack &assetPack);

} // namespace noir

#endif // NOIR_ASSETS_H
