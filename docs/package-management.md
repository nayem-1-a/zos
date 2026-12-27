# ZOS native Linux package-management prototype

## Decision

The first desktop image is Debian 13, so APT/dpkg is the supported host distribution package manager. It has signed repository metadata, dependency solving, broad maintenance, and offline cache support. ZOS should not reimplement Debian's system package database.

Flatpak is a candidate for optional sandboxed desktop applications. It offers application-oriented distribution and sandbox permissions, but requires a compatible runtime, remotes, storage, and network access for initial downloads. It is not a replacement for OS updates or every system package.

| Need | APT/dpkg | Flatpak |
|---|---|---|
| Base OS and libraries | Best fit | Not intended for base OS |
| Desktop app sandbox | Limited by package defaults | Stronger app sandbox model |
| Trust | Signed Debian repository metadata | Signed repository commits/remote trust |
| Offline | APT package cache and local .deb | Downloaded refs/runtimes can be used offline |
| Maintenance | Debian security and stable updates | App publisher/runtime maintenance |

## Trust and privilege policy

- Debian system packages are trusted through signed repository metadata and APT's configured archive keys.
- The ZOS fixture prototype requires a detached Ed25519 signature over the exact manifest bytes, verified by OpenSSL using a public key supplied by the caller.
- SHA-256 hashes verify each payload file against the signed manifest; a hash alone is not publisher authentication.
- The prototype never invokes APT, dpkg, sudo, or a shell.
- The install root is a required explicit directory argument and is restricted to a dedicated child directory of the system temporary directory. It cannot target host system paths or the host package database.
- The prototype runs as the invoking user and never silently elevates privileges.
- A new version is unpacked into a temporary staging directory and published only after all archive paths and hashes validate.
- Fixture payloads are capped at 10 MiB per file and 50 MiB total to limit accidental archive expansion.
- The active-version pointer is written atomically. The previous version remains available for explicit rollback.
- Removal deactivates a package version; cached version data is retained so rollback and inspection remain possible.

## Fixture prototype

The Python prototype accepts a local ZIP package fixture containing `manifest.json` and only the payload files listed in that manifest. It is intentionally not a production repository client and does not download from arbitrary URLs.

Create a throwaway signed fixture (the helper keeps its private test key in a temporary directory outside the repository):

```sh
bash scripts/create-package-fixture.sh
```

Then use the printed package, public-key, and signature paths:

```sh
python3 tools/zos_pkg.py install /tmp/zos-fixtures.XXXXXX/hello-1.0.0.zip \
  --root /tmp/zos-package-root \
  --public-key /tmp/zos-fixtures.XXXXXX/public.pem \
  --signature /tmp/zos-fixtures.XXXXXX/hello-1.0.0.sig
python3 tools/zos_pkg.py list --root /tmp/zos-package-root
python3 tools/zos_pkg.py rollback hello --root /tmp/zos-package-root
python3 tools/zos_pkg.py remove hello --root /tmp/zos-package-root
```

Replace the example temporary directory with the exact path printed by the helper.

## Tests

```sh
python3 -m unittest discover -s tests -p 'test_zos_pkg.py' -v
```

Tests cover a valid signed fixture, invalid signature/hash, archive path traversal, missing package/download input, unsafe system install roots, package-id traversal, and incomplete installation without publishing a partial active version.

## Production gaps

This is a test-fixture prototype, not a production package manager. It does not yet implement dependency resolution, remote repository metadata, key rotation/revocation, sandbox policy, delta updates, garbage collection, or integration with a system updater. Those require a separate threat model and review.
