#!/bin/sh
HERE="$(dirname "$0")"
EXTDIR="$(cd "$HERE/.." && pwd)"
cd "$EXTDIR" || exit 1

export KINDLELICHESS_HOME="$EXTDIR"
export LD_LIBRARY_PATH="$EXTDIR/lib:$LD_LIBRARY_PATH"

mkdir -p "$EXTDIR/data"
[ -f "$EXTDIR/bin/kindlelichess" ] && chmod +x "$EXTDIR/bin/kindlelichess"
"$EXTDIR/bin/kindlelichess" >> "$EXTDIR/data/kindlelichess.log" 2>&1
