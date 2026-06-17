#include "net/proxy_config.hpp"

namespace kindlelichess::net {
namespace {

bool is_lichess_origin_host(const std::string& host) {
    return host == "lichess.org" || (host.size() > 12 && host.compare(host.size() - 12, 12, ".lichess.org") == 0);
}

} // namespace

ProxyValidation validate_proxy_config(const ProxyConfig& cfg) {
    if (cfg.mode == ProxyMode::Direct) return {true, ""};
    if (cfg.mode == ProxyMode::HttpConnect) {
        if (cfg.host.empty()) return {false, "HTTP CONNECT proxy host is required."};
        if (cfg.port <= 0 || cfg.port > 65535) return {false, "HTTP CONNECT proxy port is invalid."};
        if (cfg.host.find('@') != std::string::npos) return {false, "Proxy credentials are not supported in GA."};
        return {true, ""};
    }
    return {false, "Unsupported proxy mode."};
}

bool proxy_bypasses_host(const ProxyConfig& cfg, const std::string& host) {
    if (cfg.mode != ProxyMode::Direct && is_lichess_origin_host(host)) return false;
    for (const auto& item : cfg.bypass_hosts) {
        if (item.empty()) continue;
        if (item[0] == '.') {
            if (host.size() >= item.size() && host.compare(host.size() - item.size(), item.size(), item) == 0) return true;
        } else if (host == item) return true;
    }
    return false;
}

} // namespace kindlelichess::net
