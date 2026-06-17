#!/usr/bin/env python3
import re
import subprocess
import sys
from pathlib import Path

root = Path(sys.argv[1]).resolve()
source_roots = [root / 'src', root / 'extension']
package_roots = [root / 'dist', root / 'extension']
binary_candidates = [root / 'builddir/kindlelichess-cli', root / 'builddir/kindlelichess-gtk']

capability_terms = [
    'stockfish', 'bestmove', 'go movetime', 'uci engine', 'tablebase',
    'opening book', 'analysis board', 'requesthint', 'request_hint',
    'local undo', 'local_undo', 'bot api', 'chess engine'
]
child_process_patterns = [
    r'\bfork\s*\(', r'\bexec[lvpea]*\s*\(', r'\bsystem\s*\(',
    r'\bpopen\s*\(', r'\bposix_spawn\s*\('
]
findings = []

def scan_text_file(path: Path, label: str) -> None:
    try:
        data = path.read_text(errors='ignore')
    except Exception as exc:
        findings.append(f'{label}:{path.relative_to(root)} unreadable: {exc}')
        return
    low = data.lower()
    for term in capability_terms:
        if term in low:
            findings.append(f'{label}:{path.relative_to(root)} contains prohibited capability marker {term!r}')
    for pat in child_process_patterns:
        if re.search(pat, data):
            findings.append(f'{label}:{path.relative_to(root)} contains child-process call matching {pat}')

for base in source_roots:
    if not base.exists():
        continue
    for path in base.rglob('*'):
        if path.is_file() and path.suffix.lower() not in {'.png', '.jpg', '.jpeg', '.pem'}:
            scan_text_file(path, 'source')

for base in package_roots:
    if not base.exists():
        continue
    for path in base.rglob('*'):
        if not path.is_file():
            continue
        low_name = str(path.relative_to(root)).lower()
        for term in ['stockfish', 'engine', 'hint', 'tablebase', 'opening-book', 'analysis']:
            if term in low_name:
                findings.append(f'package:{path.relative_to(root)} has prohibited package path marker {term!r}')
        if path.suffix.lower() not in {'.png', '.jpg', '.jpeg', '.pem', '.zip'}:
            scan_text_file(path, 'package')

for binary in binary_candidates:
    if not binary.exists():
        continue
    data = binary.read_bytes().lower()
    for term in capability_terms:
        if term.encode() in data:
            findings.append(f'binary:{binary.relative_to(root)} contains prohibited string {term!r}')
    for sym_tool in ('nm',):
        try:
            out = subprocess.run([sym_tool, str(binary)], text=True, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, check=False).stdout.lower()
        except FileNotFoundError:
            out = ''
        for sym in [' fork', ' exec', ' system', ' popen', 'posix_spawn', 'bestmove']:
            if sym in out:
                findings.append(f'symbols:{binary.relative_to(root)} contains prohibited symbol marker {sym!r}')

if findings:
    print('\n'.join(findings))
    sys.exit(1)
print('fair-play scan passed: source/package/binary/symbol/child-process surfaces clean')
