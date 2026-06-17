#include "test_support.hpp"
#include "auth/pkce.hpp"
#include "auth/token_redactor.hpp"
#include "net/proxy_config.hpp"
using namespace kindlelichess::auth;
using namespace kindlelichess::net;

TEST_CASE(UT_AUTH_PKCE_VECTOR) {
    std::string verifier = "dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk";
    CHECK_TRUE(is_valid_code_verifier(verifier));
    CHECK_EQ(pkce_s256_challenge(verifier), std::string("E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM"));
}

TEST_CASE(UT_REDACT_SECRETS) {
    auto out = redact_secrets("Authorization: Bearer abc.def access_token=secret&code_verifier=vv http://user:pass@proxy");
    CHECK_TRUE(out.find("abc.def") == std::string::npos);
    CHECK_TRUE(out.find("secret") == std::string::npos);
    CHECK_TRUE(out.find("vv") == std::string::npos);
    CHECK_TRUE(out.find("user:pass") == std::string::npos);
    CHECK_TRUE(out.find("http://[REDACTED]@proxy") != std::string::npos);
}

TEST_CASE(UT_PROXY_GA_POLICY) {
    ProxyConfig direct;
    CHECK_TRUE(validate_proxy_config(direct).ok);
    ProxyConfig proxy{ProxyMode::HttpConnect, "127.0.0.1", 8080, {".local", "lichess.org"}};
    CHECK_TRUE(validate_proxy_config(proxy).ok);
    CHECK_TRUE(proxy_bypasses_host(proxy, "foo.local"));
    CHECK_TRUE(!proxy_bypasses_host(proxy, "lichess.org"));
    CHECK_TRUE(!proxy_bypasses_host(proxy, "api.lichess.org"));
    ProxyConfig direct_bypass{ProxyMode::Direct, "", 0, {"lichess.org"}};
    CHECK_TRUE(proxy_bypasses_host(direct_bypass, "lichess.org"));
    ProxyConfig bad{ProxyMode::HttpConnect, "user@host", 8080, {}};
    CHECK_TRUE(!validate_proxy_config(bad).ok);
}
