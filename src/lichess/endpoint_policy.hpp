#pragma once
#include <string>

namespace kindlelichess::lichess {

enum class ActionKind { Move, Draw, Resign, ChallengeCreate, ChallengeAccept, ChallengeDecline };
enum class ActionEvidence { Success, Failure, Unresolved };

struct ChallengePolicyResult {
    bool can_accept = false;
    std::string reason;
};

ChallengePolicyResult evaluate_incoming_challenge(const std::string& variant_key, const std::string& speed, bool initial_position);
bool is_ga_challenge_preset(const std::string& clock_limit_seconds, const std::string& increment_seconds);
ActionEvidence classify_ambiguous_action(ActionKind kind, bool canonical_success, bool canonical_failure, int elapsed_seconds);

} // namespace kindlelichess::lichess
