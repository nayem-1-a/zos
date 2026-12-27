# ZOS — System Architecture

**Version:** 0.4  
**Status:** Architecture proposal and prototype boundary  
**Targets:** Desktop first; mobile feasibility in parallel

## 1. Purpose

ZOS is an independent project exploring a unified computing environment for desktop and mobile devices. Its long-term goal is to make applications from different ecosystems easier to discover and use through one coherent experience.

ZOS is not a new kernel intended to replace Linux, and it is not currently a bootable operating system. Compatibility is not automatic: each application ecosystem needs its own supported runtime, platform APIs, graphics integration, packaging, and security model.

## 2. Current implementation (0.3 prototype)

The repository currently contains a C++17 user-space prototype built with CMake. It includes:

- Hardware and host-system information detection.
- A system status view.
- An application registry and metadata model.
- Runtime capability and implementation-status reporting.
- An interactive command-line desktop shell.
- Automated CMake/CTest coverage for hardware and core behavior.

The prototype runs as a normal program on its host operating system. It does not boot independently, manage kernel processes or memory, provide device drivers, or run Windows, Android, macOS, or iOS applications.

## 3. Target architecture

The proposed system is divided into independently testable layers.

### Layer 1: Linux platform foundation

The first desktop distribution is expected to use an established Linux distribution and its kernel. This avoids duplicating mature kernel functionality.

Responsibilities supplied by the Linux platform include process scheduling, virtual memory, device drivers, filesystems, networking, and kernel security. The base distribution, kernel release policy, and image-building approach remain open decisions.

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
3. Evaluate Linux base distributions and desktop frameworks using documented criteria.
4. Produce a reproducible desktop development image.
5. Integrate and test native Linux application workflows.
6. Build a separate mobile feasibility prototype.
7. Evaluate Windows and Android compatibility independently.
8. Expand hardware support, security testing, and release automation.

## 6. Open technical decisions

The following choices require evidence from prototypes before adoption: base distribution, kernel support policy, desktop framework and display protocol, system-service IPC, package/update system, mobile device support matrix, and compatibility runtime versions.

## 7. Long-term vision

ZOS aims to become a maintainable, secure, modular computing ecosystem across desktop and mobile devices. Every compatibility claim must be backed by reproducible tests and a documented support matrix.

**ZOS — One OS. All Apps. One Ecosystem.**
