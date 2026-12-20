#pragma once
#include &lt;cstdint&gt;
#include &lt;filesystem&gt;
#include &lt;string&gt;
#include &lt;vector&gt;
namespace aether {
struct LuaFileEntry { std::filesystem::path path; std::string filename; std::uintmax_t size_bytes{}; };
class LocalLuaCatalog {
public:
  static std::filesystem::path default_directory();
  static std::vector&lt;LuaFileEntry&gt; list(const std::filesystem::path&amp; directory);
};
}
