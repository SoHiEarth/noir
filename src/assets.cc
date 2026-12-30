#include "noir/assets.h"
#include "noir/log.h"
#include <filesystem>
#include <pugixml.hpp>

noir::AssetPack noir::LoadAssets(const std::filesystem::path &path) {
  AssetPack asset_pack;
  if (!std::filesystem::exists(path) || std::filesystem::is_directory(path)) {
    noir::Log(noir::ERROR,
              std::format("Path does not exist: {}", path.string()));
    return asset_pack;
  }
  pugi::xml_document doc;
  pugi::xml_parse_result result = doc.load_file(path.string().c_str());
  if (!result) {
    noir::Log(noir::ERROR, std::format("Failed to load assets.xml: {}",
                                       result.description()));
    return asset_pack;
  }
  asset_pack.path = path;
  pugi::xml_node root = doc.child("AssetPack");
  for (pugi::xml_node asset_node : root.children("Asset")) {
    Asset asset;
    asset.name = asset_node.attribute("name").as_string();
    asset.path =
        path.parent_path() / (asset_node.attribute("path").as_string());
    asset_pack.assets.push_back(asset);
  }
  noir::Log(noir::INFO,
            std::format("Loaded asset pack: {}", asset_pack.path.string()));
  return asset_pack;
}

void noir::DumpAssets(const noir::AssetPack &assetPack) {
  pugi::xml_document doc;
  pugi::xml_node root = doc.append_child("AssetPack");

  for (const auto &asset : assetPack.assets) {
    pugi::xml_node asset_node = root.append_child("Asset");
    asset_node.append_attribute("name") = asset.name.c_str();
    asset_node.append_attribute("path") = asset.path.string().c_str();
  }

  doc.save_file((assetPack.path / "assets.xml").string().c_str());
}
