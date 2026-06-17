#!/usr/bin/env python3
import sys
from pathlib import Path
root=Path(sys.argv[1]).resolve()
required=[root/'extension/kindlelichess/config.xml', root/'extension/kindlelichess/menu.json', root/'extension/kindlelichess/bin/start.sh']
missing=[str(p.relative_to(root)) for p in required if not p.exists()]
if missing:
    print('missing package files: '+', '.join(missing)); sys.exit(1)
violations=[]
for p in (root/'extension').rglob('*'):
    name=p.name.lower()
    for bad in ['stockfish','engine','hint','tablebase','analysis','opening-book']:
        if bad in name:
            violations.append(f'fair-play package path marker {bad!r}: {p.relative_to(root)}')
if violations:
    print('\n'.join(violations)); sys.exit(1)
print('package layout scan passed')
