#pragma once
#include "net/proxy_config.hpp"
#include <string>
namespace kindlelichess::persistence {
struct Settings { net::ProxyConfig proxy; std::string ca_pem_path; };
std::string serialize_settings(const Settings& settings);
bool parse_settings(const std::string& text, Settings& settings, std::string& error);
}
