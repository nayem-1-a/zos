# ZOS Hybrid Architecture

**Decision status:** Accepted project direction  
**Initial implementation:** Linux-based user space and Debian live image  
**Long-term direction:** ZOS-owned platform services and independently researched kernel components  
**Targets:** x86_64 desktop first; ARM64 mobile feasibility in parallel

## 1. Architecture intent

ZOS follows a staged hybrid strategy:

1. Start with a maintained Linux distribution and upstream Linux kernel.
2. Build ZOS-owned user-space services, hardware abstraction interfaces, application framework, and device-specific experiences.
3. Introduce ZOS-maintained components only where a concrete requirement and test coverage justify them.
4. Research kernel independence in an isolated experimental track. Do not replace the production Linux foundation until a separate decision demonstrates equivalent hardware support, security, stability, and maintainability.

"Hybrid" does not mean that ZOS currently has its own kernel. The current bootable-image effort uses Debian 13 (Trixie), Debian's Linux kernel, and Debian's boot infrastructure.

## 2. Layer model

| Layer | Responsibility | Initial implementation |
|---|---|---|
| Firmware and boot chain | Firmware handoff, boot menu, kernel and initramfs loading | Debian live-build boot chain |
| Kernel and drivers | Scheduling, virtual memory, device drivers, filesystems, networking | Debian Linux kernel |
| Hardware abstraction | Stable ZOS-facing hardware capabilities and platform discovery | Existing `src/hal` C++ prototype; expand behind tested interfaces |
| ZOS core services | Lifecycle, settings, storage/network integration, permissions, update orchestration | Incremental user-space services |
| Runtime adapters | Native Linux and separately evaluated compatibility environments | Linux first; other runtimes remain explicitly experimental |
| Application framework | Stable APIs, toolkit integration, application lifecycle | Design and prototype incrementally |
| User experience | Desktop and mobile shells, launcher, settings, notifications | Debian/Xfce live desktop as initial base; ZOS shell evolves separately |
| Applications | First-party and third-party applications | Existing C++ prototype and desktop launch-entry experiments |

The C++ `zos-core` executable is a user-space prototype. It is not the kernel, init system, or privileged process manager.

## 3. Platform strategy

### Desktop

- Initial target: x86_64 / Debian amd64.
- Base: Debian 13 (Trixie) live image.
- Kernel and drivers: Debian-supported Linux packages.
- Initial desktop session: Xfce with LightDM.
- Build and boot validation: live-build plus QEMU smoke test.
- Existing CMake/CTest suite remains independent of image construction.

### Mobile

- Initial feasibility target: ARM64 Android emulator/app prototype.
- A ZOS Android application running inside Android is not a bootable ZOS mobile operating system.
- A bootable mobile image requires a supported reference device, boot-chain access, kernel/BSP support, graphics, touch, audio, radio, power management, and update strategy.
- Share portable core interfaces where practical; keep device-specific HAL, power, input, graphics, and UI adapters separate.

## 4. Kernel evolution policy

Kernel work proceeds in controlled stages:

1. **Upstream foundation:** use and update the distribution kernel.
2. **ZOS user-space ownership:** implement services and stable interfaces without forking kernel code.
3. **Targeted kernel integration:** evaluate upstream configuration, existing drivers, and narrowly scoped patches only when a documented hardware or security requirement exists.
4. **Independent research:** prototype kernel subsystems in a separate branch/repository or clearly isolated build target; never make experimental kernel code a dependency of the supported image.
5. **Replacement decision:** require a separate architecture decision, reproducible boot tests, driver coverage, security review, recovery/update design, and demonstrated maintenance capacity before considering a production kernel replacement.

No kernel replacement date is promised.

## 5. Application compatibility policy

ZOS does not promise one universal executable format.

| Application ecosystem | Strategy | Support statement |
|---|---|---|
| ZOS-native | ZOS SDK and native runtime | Planned |
| Linux | Native Linux ABI and distribution packages | Initial integration target |
| Windows | Wine/Proton evaluation | Per-application testing only |
| Android | Waydroid/AOSP evaluation | Host/kernel/graphics dependent; not a bootable mobile OS |
| macOS/iOS | Research only | No implementation or compatibility promise |

Compatibility claims must cite a tested host, architecture, application version, runtime version, and test result.

## 6. Security boundaries

- Keep ordinary applications unprivileged.
- Prefer existing Linux user, group, namespace, cgroup, seccomp, and filesystem permission mechanisms where applicable.
- Treat compatibility runtimes as separate trust boundaries.
- Verify package sources and signatures before installation.
- Keep system update and rollback operations explicit.
- Do not expose privileged host interfaces directly to untrusted applications.
- Record third-party licenses and notices; do not assume the ZOS license overrides dependency licenses.

## 7. Build and verification gates

| Gate | Required evidence |
|---|---|
| C++ core | CMake configure/build and CTest pass |
| Component tests | Python unittest suites pass |
| Live image | Clean Debian live-build completes and ISO checksum is produced |
| QEMU boot | QEMU serial log proves kernel and userspace startup |
| Desktop session | Separate GUI session and launcher smoke tests pass |
| Mobile feasibility | Exact emulator/device, install/launch result, and support limitations documented |

A successful kernel/userspace boot is not proof that every desktop component, physical device, or application runtime works.

## 8. Related decisions

- [ADR 0001 — Linux desktop image foundation](adr/0001-linux-desktop-image.md)
- [ADR 0002 — Hybrid architecture and kernel evolution](adr/0002-hybrid-architecture.md)
- [Repository structure and migration policy](repository-structure.md)
- [Bootable image build and QEMU test guide](bootable-image.md)
- [Platform strategy](platforms.md)
