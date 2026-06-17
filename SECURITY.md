# Security policy

Do not publish official packages with unresolved Critical/High findings, disabled TLS verification, credential leakage, or fair-play prohibited features.

Secrets that must always be redacted: OAuth bearer tokens, authorization codes, PKCE verifiers, refresh tokens if ever introduced, pairing secrets, and proxy credentials.

Report vulnerabilities privately to the project maintainer until a public channel is established. Release artifacts must include dependency versions, checksums, CA provenance, and SBOM/license evidence.
