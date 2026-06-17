#!/bin/sh
set -eu
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BIN="${1:-$ROOT/builddir_kindlehf/kindlelichess-cli}"
OUT="$ROOT/dist"
EXT="$OUT/kindlelichess"
python3 "$ROOT/scripts/fairplay_scan.py" "$ROOT"
rm -rf "$OUT"
mkdir -p "$EXT/bin" "$EXT/data" "$EXT/pieces" "$EXT/certs" "$EXT/licenses"
cp "$ROOT/extension/kindlelichess/config.xml" "$EXT/config.xml"
cp "$ROOT/extension/kindlelichess/menu.json" "$EXT/menu.json"
cp "$ROOT/extension/kindlelichess/bin/start.sh" "$EXT/bin/start.sh"
cp "$BIN" "$EXT/bin/kindlelichess"
cp -R "$ROOT/extension/kindlelichess/pieces" "$EXT/"
cp -R "$ROOT/extension/kindlelichess/certs" "$EXT/"
cp "$ROOT/LICENSE" "$EXT/licenses/LICENSE-KindleLichess.txt"
chmod +x "$EXT/bin/start.sh" "$EXT/bin/kindlelichess"
python3 "$ROOT/scripts/verify_package_layout.py" "$ROOT"
( cd "$OUT" && zip -r kindlelichess-kual.zip kindlelichess >/dev/null )
( cd "$OUT" && shasum -a 256 kindlelichess-kual.zip > SHA256SUMS.txt )
echo "Created: $OUT/kindlelichess-kual.zip"
