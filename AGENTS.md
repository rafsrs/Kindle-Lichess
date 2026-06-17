# KindleLichess project guidance

Follow the repository-level OMX instructions from the session. This project is a native Kindle/KUAL Lichess client. Security, fair-play, and server-authoritative state are release blockers.

Project-specific rules:
- Do not add online engine, hint, opening-book, tablebase, local analysis, local undo, or Bot API capability.
- Do not log bearer tokens, PKCE verifiers, authorization codes, proxy credentials, or full secret-bearing URLs.
- Lichess server snapshots are canonical; local pending actions never become authoritative without stream confirmation.
- Keep extension/package paths under the KindleLichess namespace (`kindlelichess`, `KINDLELICHESS_HOME`).
