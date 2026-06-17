#!/usr/bin/env python3
import re
import sys
from pathlib import Path

root = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path.cwd()
path = root / '.omx/evidence/stage0-stage0a-preflight-index.md'
if not path.exists():
    print(f'missing preflight index: {path.relative_to(root)}')
    sys.exit(1)
text = path.read_text()
required_gates = [
    'S0-LIC-001', 'S0-VIS-001', 'S0-BUILD-001', 'S0-KINDLE-001', 'S0-QEMU-001',
    'S0A-DEV-001', 'S0A-OAUTH-001', 'S0A-COMP-001', 'S0A-TRANS-001',
    'S0A-TLS-001', 'S0A-PROXY-001', 'S0A-LIVE-001', 'S7-SEC-001',
]
missing = [gate for gate in required_gates if gate not in text]
if missing:
    print('missing gates: ' + ', '.join(missing))
    sys.exit(1)
if 'BLOCKED_PENDING_EXTERNAL_EVIDENCE' not in text:
    print('preflight index must not imply Stage 0A completion')
    sys.exit(1)
if re.search(r'\| S0A-[^|]+\|[^\n]+\| pass \|', text):
    print('Stage 0A gates cannot be pass in local-only preflight evidence')
    sys.exit(1)
if 'Public release: **NO-GO**' not in text or 'Stage 0A completion: **NO-GO**' not in text:
    print('missing explicit no-go statements')
    sys.exit(1)
print('preflight index scan passed')
