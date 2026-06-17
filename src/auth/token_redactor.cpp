#include "auth/token_redactor.hpp"

#include <regex>

namespace kindlelichess::auth {

std::string redact_secrets(const std::string& input) {
    std::string out = input;
    const std::regex bearer(R"((Authorization:\s*Bearer\s+)[A-Za-z0-9._~+\-/=]+)", std::regex::icase);
    out = std::regex_replace(out, bearer, "$1[REDACTED]");
    const std::regex kv(R"(((access_token|refresh_token|code_verifier|code|pairing_secret)=)[^&\s]+)", std::regex::icase);
    out = std::regex_replace(out, kv, "$1[REDACTED]");
    const std::regex proxy(R"((https?://)([^/@\s:]+):([^/@\s]+)@)", std::regex::icase);
    out = std::regex_replace(out, proxy, "$1[REDACTED]@");
    return out;
}

} // namespace kindlelichess::auth
