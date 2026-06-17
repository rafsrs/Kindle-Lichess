#include "persistence/settings_store.hpp"
#include <sstream>
namespace kindlelichess::persistence {
std::string serialize_settings(const Settings& settings) {
    std::ostringstream os;
    os << "proxy_mode=" << (settings.proxy.mode == net::ProxyMode::Direct ? "direct" : "http-connect") << "\n";
    os << "proxy_host=" << settings.proxy.host << "\n";
    os << "proxy_port=" << settings.proxy.port << "\n";
    os << "ca_pem_path=" << settings.ca_pem_path << "\n";
    return os.str();
}
bool parse_settings(const std::string& text, Settings& settings, std::string& error) {
    std::istringstream ss(text);
    std::string line;
    while (std::getline(ss, line)) {
        const std::string::size_type separator = line.find('=');
        if (separator >= line.size()) {
            continue;
        }
        const std::string k = line.substr(0, separator);
        const std::string v = line.substr(separator + 1);
        if (k == "proxy_mode") {
            if (v == "direct") settings.proxy.mode = net::ProxyMode::Direct;
            else if (v == "http-connect") settings.proxy.mode = net::ProxyMode::HttpConnect;
            else { error = "Unsupported proxy mode."; return false; }
        } else if (k == "proxy_host") settings.proxy.host = v;
        else if (k == "proxy_port") {
            try {
                settings.proxy.port = std::stoi(v.empty() ? "0" : v);
            } catch (...) {
                error = "Proxy port must be numeric.";
                return false;
            }
        }
        else if (k == "ca_pem_path") settings.ca_pem_path = v;
    }
    auto valid = net::validate_proxy_config(settings.proxy);
    if (!valid.ok) { error = valid.error; return false; }
    return true;
}
}
