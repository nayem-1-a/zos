# ADR 0002: Hybrid architecture and kernel evolution

- **Status:** Accepted project direction
- **Date:** 2026-12-29
- **Decision owners:** ZOS maintainers

## Context

ZOS targets a shared computing experience across desktop and mobile. Building a new kernel and complete driver ecosystem before validating the user-space platform would create unnecessary risk and delay a usable system. The repository already contains a C++17 user-space prototype, a Debian 13 live-image pipeline, and separate desktop/mobile feasibility work.

## Decision

Adopt a staged hybrid architecture:

- Use a maintained Linux distribution and upstream Linux kernel for the initial supported image.
- Build ZOS-owned user-space core services, HAL interfaces, framework, runtimes, and device-specific user experiences.
- Keep desktop and mobile hardware integration separate while sharing portable interfaces and services.
- Research independently owned kernel components only in isolated experimental work.
- Require a future ADR before any production kernel replacement or broad kernel fork.

The initial desktop foundation remains Debian 13 (Trixie), x86_64/amd64, Debian's Linux kernel, and the existing live-build/QEMU pipeline as specified in ADR 0001.

## Non-goals

This decision does not claim that ZOS currently has:
- An independently developed kernel.
- A bootable mobile operating system.
- General Windows, Android, macOS, or iOS application compatibility.
- Universal hardware support.

## Consequences

- The first usable system can be delivered using maintained upstream kernel and driver infrastructure.
- ZOS-specific work can focus on stable user-space interfaces and device experiences.
- Kernel research cannot destabilize the supported image.
- The project must maintain clear compatibility matrices and automated verification.
- A future independent kernel would require demonstrated driver coverage, boot reliability, security review, update/recovery design, and maintainable engineering capacity.

## Review triggers

Revisit this decision if the upstream Linux foundation blocks a documented ZOS requirement, a supported mobile reference device demands a different kernel strategy, or kernel research produces independently verifiable evidence sufficient for a new production decision.
