# Architecture

The implementation follows the approved PRD boundaries: chess domain, Lichess protocol adapter, network/framing layer, authentication, app state, persistence, and UI are separated so server snapshots remain authoritative and fair-play prohibited code cannot be linked into online gameplay.
