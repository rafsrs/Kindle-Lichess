#pragma once
#include <string>

namespace kindlelichess::auth {

bool is_valid_code_verifier(const std::string& verifier);
std::string base64url_encode(const unsigned char* data, unsigned long len);
std::string pkce_s256_challenge(const std::string& verifier);

} // namespace kindlelichess::auth
