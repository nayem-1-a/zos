# ZOS — Platform Architecture

**Project:** ZOS  
**Current prototype:** 0.3.0  
**Targets:** Desktop and Mobile

## 1. Project Goal

ZOS aims to provide a unified operating-system ecosystem across desktop and mobile devices. This is a long-term goal, not a claim that every platform or application format currently runs.

## 2. Desktop Target

Target devices:
- Desktop computers and laptops
- x86_64 and ARM64 hardware

Planned foundation:
- Linux kernel
- ZOS desktop environment
- Hardware abstraction layer
- Application compatibility integrations

## 3. Mobile Target

Target devices:
- Smartphones and tablets
- Primarily ARM64 hardware

Research direction:
- Android-compatible Linux kernel environment
- ZOS mobile interface
- Touchscreen and mobile hardware integration

Mobile support is not implemented in the current prototype.

## 4. Shared Components

Desktop and mobile are intended to share:
- ZOS Core libraries and stable APIs
- System service interfaces
- Security architecture
- Application metadata
- Package-management concepts
- Developer tools

Shared interfaces must not assume that desktop and mobile have identical hardware, permissions, or lifecycle rules.

## 5. Application Compatibility Strategy

### Desktop
- Native Linux applications are the first practical integration target.
- Windows applications may be evaluated through Wine/Proton, subject to compatibility and licensing constraints.
- Android applications may be evaluated through Waydroid or another supported container/runtime approach.

### Mobile
- Android application compatibility is the primary research direction.
- Native ZOS applications will use shared ZOS APIs.
- Desktop application formats are not assumed to be portable to mobile.

Apple platform compatibility is a separate legal and technical research topic. ZOS does not claim to run Apple `.app` packages.

## 6. CPU Architecture

Initial targets:
- x86_64
- ARM64

Each architecture will require its own boot, kernel, driver, and release validation. The current C++ prototype only reports the host architecture; it does not provide architecture-specific kernels or drivers.

## 7. Development Priorities

1. Keep the shared core portable and tested.
2. Establish a reproducible Linux desktop build.
3. Prototype a bootable Linux-based image in an isolated virtual machine.
4. Develop and validate a separate mobile feasibility prototype.
5. Integrate compatibility runtimes individually, with security boundaries.

## 8. Current Prototype Status

The current C++17 repository is a host-side prototype. It provides hardware metadata detection, system status, application registration, runtime capability reporting, a command shell, and an in-memory service lifecycle model.

It is not a bootable operating system and does not currently provide a kernel, device drivers, process supervisor, real service manager, graphical window manager, package manager, installer, sandbox, Android runtime, Windows runtime, Apple runtime, or mobile interface.

The CI workflow builds and tests the C++ prototype on Ubuntu, Windows, and macOS. Passing those builds validates host-side source portability only; it does not validate booting ZOS on those operating systems or hardware.

## 9. Long-Term Vision

One coherent ecosystem for desktop and mobile computing, built through independently testable platform integrations.

**ZOS — One OS. All Apps. One Ecosystem.**
