#pragma once
#include <string>
#include <vector>

namespace kindlelichess::net {

enum class ProxyMode { Direct, HttpConnect };
struct ProxyConfig {
    ProxyMode mode = ProxyMode::Direct;
    std::string host;
    int port = 0;
    std::vector<std::string> bypass_hosts;
};

struct ProxyValidation {
    bool ok = false;
    std::string error;
};

ProxyValidation validate_proxy_config(const ProxyConfig& cfg);
bool proxy_bypasses_host(const ProxyConfig& cfg, const std::string& host);

} // namespace kindlelichess::net
