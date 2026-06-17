#include "test_support.hpp"
#include "app/state_machine.hpp"
#include "clock/game_clock.hpp"
#include "persistence/settings_store.hpp"
using namespace kindlelichess::app;
using namespace kindlelichess::clock;
using namespace kindlelichess::persistence;

TEST_CASE(UT_STATE_MACHINE_TRANSITIONS) {
    AppState s;
    CHECK_TRUE(transition(s, MainState::SignedOut));
    CHECK_TRUE(transition(s, MainState::Authorizing));
    CHECK_TRUE(transition(s, MainState::Lobby));
    CHECK_TRUE(!transition(s, MainState::GameFinished));
    enter_unresolved_action(s);
    CHECK_TRUE(s.overlay == OverlayState::ActionUnresolved);
}

TEST_CASE(UT_CLOCK_INTERPOLATION) {
    ClockSnapshot snap{60000, 60000, true, 1000, true};
    auto after = interpolate(snap, 2500);
    CHECK_EQ(after.white_ms, 58500L);
    CHECK_EQ(after.black_ms, 60000L);
    snap.connected = false;
    auto paused = interpolate(snap, 5000);
    CHECK_EQ(paused.white_ms, 60000L);
}

TEST_CASE(UT_SETTINGS_PROXY_PARSE) {
    Settings settings;
    std::string error;
    CHECK_TRUE(parse_settings("proxy_mode=http-connect\nproxy_host=127.0.0.1\nproxy_port=8080\n", settings, error));
    CHECK_TRUE(settings.proxy.mode == kindlelichess::net::ProxyMode::HttpConnect);
    CHECK_EQ(serialize_settings(settings).find("proxy_mode=http-connect"), 0u);
    CHECK_TRUE(!parse_settings("proxy_mode=http-connect\nproxy_host=127.0.0.1\nproxy_port=abc\n", settings, error));
}
