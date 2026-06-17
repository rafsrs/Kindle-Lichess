#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import subprocess
import sys
import tempfile
from pathlib import Path

REQUIRED = {
    "wk.png", "wq.png", "wr.png", "wb.png", "wn.png", "wp.png",
    "bk.png", "bq.png", "br.png", "bb.png", "bn.png", "bp.png",
}


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> int:
    root = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path.cwd()
    asset_dir = root / "extension/kindlelichess/pieces/default"
    generator = root / "scripts/generate_piece_assets.py"
    errors: list[str] = []
    found = {p.name for p in asset_dir.glob("*.png")}
    if found != REQUIRED:
        errors.append(f"piece asset set mismatch: missing={sorted(REQUIRED - found)} extra={sorted(found - REQUIRED)}")

    live_hashes = {p.name: sha256(p) for p in sorted(asset_dir.glob("*.png"))}
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "pieces"
        subprocess.run([sys.executable, str(generator), str(out)], check=True)
        generated_hashes = {p.name: sha256(p) for p in sorted(out.glob("*.png"))}
    if live_hashes != generated_hashes:
        errors.append("piece assets are not reproducible from scripts/generate_piece_assets.py")

    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    print("piece asset reproducibility scan passed")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
