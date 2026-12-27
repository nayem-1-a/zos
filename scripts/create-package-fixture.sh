#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
FIXTURES="${ZOS_FIXTURE_DIR:-$(mktemp -d /tmp/zos-fixtures.XXXXXX)}"
mkdir -p "$FIXTURES/payload/bin"

# Keep the throwaway signing key outside the repository by default.
openssl genpkey -algorithm ED25519 -out "$FIXTURES/private.pem"
openssl pkey -in "$FIXTURES/private.pem" -pubout -out "$FIXTURES/public.pem"
chmod 600 "$FIXTURES/private.pem"

printf '%s\n' 'ZOS package fixture: safe test payload' \
  > "$FIXTURES/payload/bin/hello.txt"
HASH="$(sha256sum "$FIXTURES/payload/bin/hello.txt" | awk '{print $1}')"
printf '{"id":"hello","version":"1.0.0","files":{"bin/hello.txt":"%s"}}\n' \
  "$HASH" > "$FIXTURES/manifest.json"

openssl pkeyutl -sign -inkey "$FIXTURES/private.pem" -rawin \
  -in "$FIXTURES/manifest.json" -out "$FIXTURES/hello-1.0.0.sig"

python3 - "$FIXTURES" <<'PY'
import pathlib
import sys
import zipfile

root = pathlib.Path(sys.argv[1])
with zipfile.ZipFile(root / "hello-1.0.0.zip", "w", zipfile.ZIP_DEFLATED) as z:
    z.write(root / "manifest.json", "manifest.json")
    z.write(root / "payload/bin/hello.txt", "bin/hello.txt")
PY

echo "Created signed fixture in: $FIXTURES"
echo "Public key: $FIXTURES/public.pem"
echo "Private key (test only): $FIXTURES/private.pem"
echo "Package: $FIXTURES/hello-1.0.0.zip"
echo "Signature: $FIXTURES/hello-1.0.0.sig"
