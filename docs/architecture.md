# ZOS — System Architecture

**Version:** 0.2  
**Status:** Initial architecture proposal

## 1. Overview

ZOS is planned as a modular Linux-based operating-system distribution with a unified desktop and separately integrated application-compatibility technologies.

**Important implementation boundary:** the current repository contains a small C++17 user-space prototype that reports host information. It does not contain a Linux kernel, bootloader, device-driver stack, desktop environment, or application runtimes. The architecture below is a target design, not a claim that these components already exist.

## 2. Target Architecture

### Layer 1: Linux Platform Foundation

ZOS will initially build on an established Linux distribution and its kernel rather than attempting to write a new general-purpose kernel.

Responsibilities inherited from the Linux platform include:
- Process and thread scheduling
- Virtual memory management
- Device-driver framework
- Filesystem support
- Networking
- Kernel security mechanisms

The base distribution and supported kernel versions remain to be selected.

### Layer 2: ZOS System Services

Planned ZOS-managed services:
- System information and hardware inventory
- Application and package integration
- Network and storage integration
- User-facing permission management
- Update orchestration

Services will use documented interfaces and least-privilege execution.

### Layer 3: Application Compatibility

Compatibility will be provided by independent, optional components. It will not be implemented as one universal executable format.

| Application ecosystem | Candidate approach | Status |
|---|---|---|
| Linux | Native packages and supported container/portal technologies | Planned |
| Windows | Wine, subject to application-specific testing | Research |
| Android | Waydroid, subject to kernel, graphics, and session requirements | Research |
| Apple platforms | No implementation commitment; legal and technical research only | Not in initial scope |

### Layer 4: ZOS Desktop

Planned components:
- Desktop shell
- Window management
- Application launcher
- File manager integration
- System settings
- Notifications

The desktop framework and display protocol are not yet selected.

### Layer 5: ZOS Application Ecosystem

Longer-term possibilities:
- Application catalogue
- Application metadata and management
- Developer tools
- Update distribution
- Optional synchronization services

Cloud services are not required for the initial system.

## 3. Security Principles

- Use existing Linux isolation and permission mechanisms.
- Keep compatibility runtimes optional and separately maintained.
- Avoid running ordinary applications with administrator privileges.
- Verify software sources and updates.
- Minimize collected data.
- Document security assumptions and limitations.

## 4. Initial Hardware Scope

The first desktop prototype will target x86_64 Linux hosts. ARM64 support will be considered after the build and packaging process is reproducible.

UEFI boot support belongs to a later distribution-image milestone, not the current C++ prototype.

## 5. Development Sequence

1. Make the current C++ prototype build reliably on supported toolchains.
2. Add tests and continuous integration.
3. Define stable core and hardware-information interfaces.
4. Select the Linux distribution base and desktop technology using explicit criteria.
5. Produce a reproducible development image or package.
6. Integrate native Linux application workflows.
7. Evaluate Windows and Android compatibility independently.
8. Harden, document, and test supported hardware configurations.

## 6. Open Technical Decisions

- Linux base distribution and release policy
- Supported kernel versions
- Desktop framework and display protocol
- System-service language and IPC
- Package/update strategy
- Windows and Android runtime support matrix
- Supported hardware and graphics drivers

These decisions require prototypes and documented evaluation before adoption.

**ZOS — One OS. All Apps. One Ecosystem.**