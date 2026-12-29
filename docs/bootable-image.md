# Building and testing the first ZOS desktop image

The first bootable ZOS image is a Debian 13 (Trixie) amd64 live desktop with Xfce. It uses Debian's kernel and boot infrastructure; it is not a new kernel and does not yet contain the full ZOS desktop shell.

See [ADR 0001](adr/0001-linux-desktop-image.md) for the platform decision and reproducibility limits.

## Build host prerequisites

Use a Debian 13 or Ubuntu Linux x86_64 build host with:

- `bash`
- `sudo` access (the live-build operation requires root)
- `live-build`
- `xorriso`
- `squashfs-tools`
- `debian-archive-keyring` for Debian Release signature verification
- At least 20 GB of free working disk space and 4 GB RAM recommended
- Internet access to the Debian package archive and Debian security archive

On Debian/Ubuntu, install the build tools with:

```sh
sudo apt-get update
sudo apt-get install --yes live-build xorriso squashfs-tools debian-archive-keyring
```

## Clean build

From the repository root:

```sh
bash scripts/build-live-image.sh
```

The script explicitly selects Debian mirrors for bootstrap, chroot, security updates, and binary metadata. It creates a clean work directory under `out/live-image/work`, builds a hybrid ISO, and writes the ISO plus SHA-256 checksum to:

```
out/live-image/artifacts/zos-trixie-amd64.iso
out/live-image/artifacts/zos-trixie-amd64.iso.sha256
```

The work directory can be overridden with `ZOS_BUILD_DIR`.

## Boot in QEMU

Install QEMU's x86_64 system emulator, then run:

```sh
bash scripts/test-live-image-qemu.sh out/live-image/artifacts/zos-trixie-amd64.iso
```

The smoke test boots the ISO with a serial console, waits for the guest kernel/userspace to start, and checks the captured boot log with `scripts/check-qemu-boot-log.py`. The validator strips ANSI color sequences before checking for a Linux kernel, systemd startup, the `sysinit.target` milestone, or a login prompt. Unit tests cover colored systemd output and negative cases. A successful smoke test proves that the image boots far enough to start Linux userspace; it does not by itself prove that every graphical desktop feature or physical device works.

For a manual graphical check, start QEMU with a display:

```sh
qemu-system-x86_64 -m 2048 -smp 2 \
  -cdrom out/live-image/artifacts/zos-trixie-amd64.iso -boot d
```

Choose the live/default boot entry and confirm that the Xfce desktop appears. Do not install the image onto a physical disk as part of this test.

## CI

The `Live image` GitHub Actions workflow installs the Debian archive keyring, builds the ISO on Ubuntu using explicit Debian mirrors, runs the QEMU boot smoke test, and uploads the ISO and checksum as workflow artifacts. The C++ cross-platform build workflow remains separate.

## Rebuild and verification notes

- The distribution codename and architecture are explicit in the build script.
- Debian mirrors are explicitly selected rather than inherited from the build host's distribution.
- The package list is version-controlled.
- Only Debian's `main` archive component is enabled by default.
- The script starts from a clean build directory.
- A SHA-256 checksum is generated for each produced ISO.

The current process is repeatable but is not yet a bit-for-bit reproducible build: package versions can change over time. A future release process should pin a dated Debian snapshot and verify two independent builds before making a stronger reproducibility claim.
