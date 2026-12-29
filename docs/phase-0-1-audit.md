# Phase 0–1 Repository Audit

**Audit date:** 2026-12-29  
**Audited branch:** `main`  
**Audited commit:** `4894354446b8107cbb27e9e8d047efbb96e7f68d3be61d20054fd514c584938b`

This report records the repository state before additional Phase 0–1 work. It is additive and does not replace the architecture, structure, image-build, or platform specifications.

## 1. Repository health and preservation

- Repository: `nayem-1-a/zos` (public).
- Default branch: `main`.
- The repository is active and writable; the audit found no need to rename or move existing source directories.
- Existing C++17 core, HAL, Debian live-image configuration, Android-hosted prototype, documentation, and tests are retained.
- No existing source files were deleted or moved as part of this audit.

## 2. Requested work: existing implementation status

| Requested item | Existing evidence | Audit result |
|---|---|---|
| Current GitHub repository audit | Repository metadata, main tree, source, scripts, tests, workflows, issues, PRs and recent commits inspected | Completed |
| Architecture Specification | `docs/hybrid-architecture.md`, `docs/adr/0002-hybrid-architecture.md` | Already implemented; no duplicate created |
| Repository Structure | `docs/repository-structure.md` | Already implemented; current paths broadly match |
| Bootable QEMU Prototype | `scripts/build-live-image.sh`, `scripts/test-live-image-qemu.sh`, `scripts/check-qemu-boot-log.py`, `docs/bootable-image.md` | Prototype exists; CI boot smoke test passed, with bootloader limitation below |
| Automated Testing | CMake/CTest, Python component tests, GitHub Actions workflows | Existing tests pass on the main C++ matrix; QEMU parser regression tests are added to the standard matrix in this change |

## 3. Architecture and structure findings

The accepted architecture is hybrid and staged:
- Debian 13 (Trixie), amd64 and Debian's Linux kernel/boot infrastructure form the first desktop image.
- ZOS-owned C++17 user-space services and HAL interfaces evolve above the Linux foundation.
- Mobile is a separate ARM64 feasibility track; an Android-hosted ZOS app is not a bootable mobile OS.
- Independent kernel research must remain isolated from the supported image.
- Windows/Android runtime support is conditional and per-runtime; no general iOS/macOS application compatibility is claimed.

The current repository layout has the expected top-level `.github`, `config`, `docs`, `mobile/android`, `scripts`, `src/core`, `src/hal`, `tests`, and `tools` areas. The existing structure specification correctly calls for additive growth rather than disruptive mass moves.

## 4. Verification evidence observed

### Cross-platform C++ build and tests
- Workflow run: [Build and test #235](https://github.com/nayem-1-a/zos/actions/runs/52550602972)
- Commit: `4894354446b8107cbb27e9e8d047efbb96e7f68d3be61d20054fd514c584938b`
- Ubuntu, Windows, and macOS jobs all completed successfully; configure, build, and CTest steps passed.

### Live image and QEMU smoke test
- Workflow run: [Live image #93](https://github.com/nayem-1-a/zos/actions/runs/52540710483)
- Tested PR head: `b02611ce6e60db7ed6e81214485829a4b13ed3dedfe9d2dfb70df5e313d45381`
- Clean ISO build, artifact upload, and QEMU boot-log validation all completed successfully.
- Artifact: `zos-trixie-amd64-live-image` (ID `18154355368`, SHA-256 digest `d30c15116830bedcdea1e360868222ad91c4f54c09659f728010626e35ebb6a5`).

**Important limit:** the current headless smoke test extracts the kernel and initramfs from the ISO and boots them with the ISO attached. It verifies Linux userspace/live-root startup, but bypasses the ISO's BIOS/UEFI bootloader menu. Firmware-to-bootloader-to-ISO boot validation remains open and must not be inferred from this result.

## 5. Remaining follow-up

- Keep issue #9 open until the BIOS/UEFI bootloader path is validated in QEMU, even though the direct-kernel live-root smoke test passes.
- Run the QEMU boot-log parser's six regression tests as part of the regular Ubuntu/Windows/macOS build matrix, not only a separate workflow that may be cancelled.
- Keep GUI desktop session, mobile physical-device, and runtime-compatibility validation in their existing issues; they are outside this Phase 0–1 completion claim.

## 6. Related specifications

- [Hybrid architecture](hybrid-architecture.md)
- [Repository structure](repository-structure.md)
- [Bootable image and QEMU test guide](bootable-image.md)
- [Cross-platform feature matrix](os-feature-matrix.md)
- [Unified experience specification](unified-experience.md)
