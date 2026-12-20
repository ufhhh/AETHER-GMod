#include "aether/config.hpp"
#include &lt;cstdlib&gt;
#include &lt;fstream&gt;
#include &lt;string&gt;
#include &lt;unordered_map&gt;
namespace aether {
namespace {
using Section = std::unordered_map&lt;std::string, std::string&gt;;
using Ini = std::unordered_map&lt;std::string, Section&gt;;
std::string trim(std::string s) {
  const auto a=s.find_first_not_of(" \t\r\n");
  if(a==std::string::npos) return {};
  const auto b=s.find_last_not_of(" \t\r\n");
  return s.substr(a,b-a+1);
}
Ini read_ini(const std::filesystem::path&amp; p) {
  Ini ini; std::ifstream in(p); std::string line, section;
  while(std::getline(in,line)) {
    line=trim(line);
    if(line.empty()||line[0]==';'||line[0]=='#') continue;
    if(line.front()=='['&amp;&amp;line.back()==']') { section=trim(line.substr(1,line.size()-2)); continue; }
    const auto pos=line.find('=');
    if(pos!=std::string::npos) ini[section][trim(line.substr(0,pos))]=trim(line.substr(pos+1));
  }
  return ini;
}
bool get_bool(const Section&amp; s,const char* k,bool fallback) {
  const auto i=s.find(k); if(i==s.end()) return fallback;
  return i-&gt;second=="true"||i-&gt;second=="1"||i-&gt;second=="yes";
}
void write_visual(std::ofstream&amp; o,const char* n,const EntityVisualConfig&amp; v) {
  o&lt;&lt;"["&lt;&lt;n&lt;&lt;"]\nenabled="&lt;&lt;(v.enabled?"true":"false")
   &lt;&lt;"\nboxes="&lt;&lt;(v.boxes?"true":"false")
   &lt;&lt;"\nnames="&lt;&lt;(v.names?"true":"false")
   &lt;&lt;"\nhealth="&lt;&lt;(v.health?"true":"false")
   &lt;&lt;"\ndistance="&lt;&lt;(v.distance?"true":"false")&lt;&lt;"\n\n";
}
}
std::filesystem::path ConfigStore::default_path() {
  const wchar_t* root=_wgetenv(L"LOCALAPPDATA");
  return (root?std::filesystem::path(root):std::filesystem::temp_directory_path())/L"AetherGMod"/L"config.ini";
}
Config ConfigStore::load(const std::filesystem::path&amp; p) {
  Config c; const auto ini=read_ini(p);
  auto apply=[&amp;](const char* n,EntityVisualConfig&amp; v) {
    const auto i=ini.find(n); if(i==ini.end()) return; const auto&amp; s=i-&gt;second;
    v.enabled=get_bool(s,"enabled",v.enabled); v.boxes=get_bool(s,"boxes",v.boxes);
    v.names=get_bool(s,"names",v.names); v.health=get_bool(s,"health",v.health);
    v.distance=get_bool(s,"distance",v.distance);
  };
  apply("players",c.players); apply("npcs",c.npcs);
  if(const auto i=ini.find("general");i!=ini.end()) {
    c.show_fps=get_bool(i-&gt;second,"show_fps",c.show_fps);
    c.show_crosshair=get_bool(i-&gt;second,"show_crosshair",c.show_crosshair);
  }
  if(const auto i=ini.find("appearance");i!=ini.end())
    if(const auto v=i-&gt;second.find("accent_color");v!=i-&gt;second.end()) c.accent_color=v-&gt;second;
  return c;
}
bool ConfigStore::save(const Config&amp; c,const std::filesystem::path&amp; p) {
  std::error_code ec; std::filesystem::create_directories(p.parent_path(),ec); if(ec) return false;
  std::ofstream o(p); if(!o) return false;
  write_visual(o,"players",c.players); write_visual(o,"npcs",c.npcs);
  o&lt;&lt;"[general]\nshow_fps="&lt;&lt;(c.show_fps?"true":"false")
   &lt;&lt;"\nshow_crosshair="&lt;&lt;(c.show_crosshair?"true":"false")
   &lt;&lt;"\n\n[appearance]\naccent_color="&lt;&lt;c.accent_color&lt;&lt;"\n";
  return o.good();
}
}
