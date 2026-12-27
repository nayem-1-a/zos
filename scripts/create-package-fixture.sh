#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
FIXTURES="$ROOT/fixtures"
mkdir -p "$FIXTURES/trust" "$FIXTURES/payload/bin"

if [[ ! -f "$FIXTURES/trust/private.pem" ]]; then
  openssl genpkey -algorithm ED25519 -out "$FIXTURES/trust/private.pem"
  openssl pkey -in "$FIXTURES/trust/private.pem" -pubout \
    -out "$FIXTURES/trust/public.pem"
  chmod 600 "$FIXTURES/trust/private.pem"
fi

printf '%s\n' 'ZOS package fixture: safe test payload' \
  > "$FIXTURES/payload/bin/hello.txt"
HASH="$(sha256sum "$FIXTURES/payload/bin/hello.txt" | awk '{print $1}')"
printf '{"id":"hello","version":"1.0.0","files":{"bin/hello.txt":"%s"}}\n' \
  "$HASH" > "$FIXTURES/manifest.json"

openssl pkeyutl -sign -inkey "$FIXTURES/trust/private.pem" -rawin \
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

echo "Created signed fixture under $FIXTURES"
