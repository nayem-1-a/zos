# ZOS — System Architecture

**Version:** 0.5  
**Status:** Architecture proposal with an initial Linux image decision  
**Targets:** Desktop first; mobile feasibility in parallel

## 1. Purpose

ZOS is an independent project exploring a unified computing environment for desktop and mobile devices. Its long-term goal is to make applications from different ecosystems easier to discover and use through one coherent experience.

ZOS follows a staged hybrid strategy: it starts with a maintained Linux distribution and upstream Linux kernel, then builds ZOS-owned user-space services, HAL interfaces, framework, and device experiences. Kernel independence is a long-term research track, not a current implementation claim. The C++ prototype and first desktop image are separate milestones. Compatibility is not automatic: each application ecosystem needs its own supported runtime, platform APIs, graphics integration, packaging, and security model. See [Hybrid Architecture](hybrid-architecture.md) and [ADR 0002](adr/0002-hybrid-architecture.md).

## 2. Current implementation

The repository contains an early C++17 user-space prototype built with CMake. It includes:

- Hardware and host-system information detection.
- A system status view.
- An application registry and metadata model.
- Runtime capability and implementation-status reporting.
- An interactive command-line desktop shell.
- Automated CMake/CTest coverage for hardware and core behavior.

The prototype runs as a normal program on its host operating system. It does not manage kernel processes or memory, provide device drivers, or run Windows, Android, macOS, or iOS applications.

The first Linux desktop image build pipeline is being introduced separately. It must pass its clean-build and QEMU boot checks before being described as a verified bootable ZOS release.

## 3. Target architecture

The proposed system is divided into independently testable layers.

### Layer 1: Linux platform foundation

The first desktop image decision is Debian 13 (Trixie), targeting x86_64 / Debian `amd64`. It uses Debian's `linux-image-amd64` kernel metapackage and a live-build-generated hybrid ISO. The initial graphical session is Xfce with LightDM.

The default image build is restricted to Debian's `main` archive component. Non-free firmware and proprietary applications are excluded, so some physical devices may need additional separately reviewed support. The exact rationale, update policy, tooling, and reproducibility boundary are recorded in [ADR 0001](adr/0001-linux-desktop-image.md).

This foundation delegates process scheduling, virtual memory, device drivers, filesystems, networking, and kernel security to Debian and Linux. ZOS will build its own user experience and services on top of these established components rather than claiming to be a new kernel.

### Layer 2: ZOS core and system services

Planned components include:

- Hardware inventory and system information.
- Application metadata and launch integration.
- Storage and network integration.
- User-facing settings and permission workflows.
- Update and package orchestration.

Services should have documented interfaces, least-privilege access, and automated tests.

### Layer 3: Application integration

There will not be one universal executable format. Each ecosystem requires a separate integration and a clearly published compatibility matrix.

| Ecosystem | Candidate approach | Status |
|---|---|---|
| Linux | Native Linux applications and package/portal integration | Initial integration target |
| Windows | Wine/Proton where appropriate | Research; application-specific testing required |
| Android | Waydroid or another compatible Android environment | Research; depends on kernel, graphics, and session support |
| macOS/iOS | No implementation commitment | Research only; technical, legal, licensing, and authorization constraints |

A file extension such as .exe, .apk, or .app alone does not guarantee that an application can run.

### Layer 4: ZOS user experience

Planned desktop components include a shell, window management, application launcher, settings, notifications, and file-management integration.

A separate mobile interface is planned for supported ARM64 devices. Desktop and mobile can share core libraries and application metadata, but hardware integration, user interface, packaging, and runtime support must be adapted to each platform.

### Layer 5: Application ecosystem

Longer-term components may include an application catalogue, developer tools, update distribution, and optional synchronization. Cloud services are not required for the initial system.

## 4. Security principles

- Prefer existing Linux isolation and permission mechanisms.
- Keep compatibility environments modular and separately maintained.
- Do not run ordinary applications with administrator privileges.
- Verify package sources and updates.
- Minimize data collection.
- Document threat assumptions and test security boundaries.

## 5. Development sequence

1. Keep the C++ prototype reproducible and continuously tested.
2. Stabilize core interfaces and hardware-information abstractions.
3. Build and verify the Debian-based desktop image.
4. Integrate and test native Linux application workflows.
5. Build a separate mobile feasibility prototype.
6. Evaluate Windows and Android compatibility independently.
7. Expand hardware support, security testing, and release automation.
8. Keep kernel independence experiments isolated until a separately reviewed production decision is justified.

## 6. Open technical decisions

The desktop base distribution and image tooling are selected for the first milestone. Remaining decisions include the long-term desktop framework and display protocol, system-service IPC, package/update system, mobile device support matrix, and compatibility runtime versions.

## 7. Long-term vision

ZOS aims to become a maintainable, secure, modular computing ecosystem across desktop and mobile devices. Every compatibility claim must be backed by reproducible tests and a documented support matrix.

**ZOS — One OS. All Apps. One Ecosystem.**
