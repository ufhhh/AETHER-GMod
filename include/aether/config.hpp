#pragma once
#include &lt;filesystem&gt;
#include &lt;string&gt;
namespace aether {
struct EntityVisualConfig {
  bool enabled{true};
  bool boxes{true};
  bool names{true};
  bool health{true};
  bool distance{true};
};
struct Config {
  EntityVisualConfig players{};
  EntityVisualConfig pcs{};
  bool show_fps{true};
  bool show_crosshair{false};
 std::string accent_color{"#8B5CF6"};
};
class ConfigStore {
public:
  static std::filesystem::path default_path();
  static Config load(const std::filesystem::path&amp; path);
  static bool save(const Config&amp; config, const std::filesystem::path&amp; path);
};
}
