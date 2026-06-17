#include "lichess/endpoint_policy.hpp"

namespace kindlelichess::lichess {

ChallengePolicyResult evaluate_incoming_challenge(const std::string& variant_key, const std::string& speed, bool initial_position) {
    if (variant_key != "standard") return {false, "Only standard chess is supported."};
    if (!initial_position) return {false, "Custom starting positions are read-only."};
    if (speed != "rapid" && speed != "classical") return {false, "Only Rapid and Classical challenges are supported in GA."};
    return {true, "Supported."};
}

bool is_ga_challenge_preset(const std::string& clock_limit_seconds, const std::string& increment_seconds) {
    return (clock_limit_seconds == "600" && increment_seconds == "0") ||
           (clock_limit_seconds == "900" && increment_seconds == "10") ||
           (clock_limit_seconds == "1800" && increment_seconds == "0");
}

ActionEvidence classify_ambiguous_action(ActionKind, bool canonical_success, bool canonical_failure, int elapsed_seconds) {
    if (canonical_success) return ActionEvidence::Success;
    if (canonical_failure) return ActionEvidence::Failure;
    if (elapsed_seconds >= 30) return ActionEvidence::Unresolved;
    return ActionEvidence::Unresolved;
}

} // namespace kindlelichess::lichess
