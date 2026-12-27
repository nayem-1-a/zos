# ZOS Collaboration Roadmap

**Status:** Proposed  
**Project stage:** Early C++17 desktop prototype  
**Target platforms:** Desktop and mobile

## Purpose

This document describes how ZOS can become easier for independent contributors, academic communities, and experienced open-source engineers to evaluate and contribute to. It is an outreach plan, not a statement that any external organization has agreed to participate.

## Current baseline

The repository currently contains a C++17 desktop prototype with hardware detection, an application catalog, runtime capability metadata, an interactive shell, CMake build configuration, and tests.

ZOS is not currently a bootable operating system. A Linux-based bootable foundation, a production desktop environment, a mobile build, and third-party application compatibility runtimes remain future work.

## Workstreams

### 1. Engineering foundation

- Keep the current prototype buildable while architecture evolves.
- Define stable interfaces between core services, hardware abstraction, platform shells, and runtime adapters.
- Add automated builds and tests for supported host platforms.
- Record design decisions and compatibility claims with evidence.
- Establish security review and dependency governance before accepting runtime integrations.

### 2. Desktop and mobile architecture

- Desktop: initially investigate a Linux-based x86_64 foundation; document ARM64 as a future target.
- Mobile: investigate an Android-compatible ARM64 foundation and device-specific constraints.
- Share platform-neutral core APIs where this does not compromise platform-specific requirements.
- Do not promise one binary will run on every device or architecture.

### 3. Open-source community

- Use issues for proposals and bugs, and pull requests for reviewable changes.
- Require tests and documentation for behavior changes.
- Keep `main` protected and use reviewed pull requests.
- Label beginner-friendly tasks only when they are genuinely scoped and supported.
- Publish milestones only when maintainers can explain how completion will be verified.

### 4. Google technology evaluation

Evaluate technologies individually; do not add dependencies merely for branding.

| Technology | Potential role | Important boundary |
|---|---|---|
| Android Open Source Project (AOSP) | Mobile OS foundation and Android compatibility research | AOSP is a substantial platform, not a drop-in library; device support and licensing must be reviewed. |
| Chromium | Browser engine or browser distribution research | Chromium is a large project with platform, build, security, and maintenance requirements. |
| Flutter | Cross-platform application UI framework | Flutter can support ZOS apps only after supported embedder, graphics, input, and platform services exist. |
| Firebase | Optional cloud services for apps or developer tooling | Firebase is not an OS kernel or local system service; data handling, platform support, and service terms must be reviewed. |

For each proposed integration, create a design issue covering use case, upstream project, license, platform support, security, resource cost, maintenance owner, and a small proof of concept. Keep integrations optional until they pass review.

### 5. External outreach

1. Make the repository build instructions and project status reproducible.
2. Publish architecture, contribution, governance, security, and roadmap documents.
3. Create small, well-scoped issues with acceptance criteria.
4. Share the project through relevant public open-source communities and developer forums without implying endorsement.
5. Ask for specific feedback or a bounded code review rather than requesting an organization to take over the project.
6. Consider formal programs only when their eligibility, timing, organizational requirements, and project maturity fit.

## Suggested milestones

### M0 — Contributor-ready foundation
- Documentation and contribution process published.
- License decision recorded and approved by the project owner.
- CI build and tests green.
- Main-branch review policy documented.

### M1 — Architecture validation
- Desktop and mobile target architectures documented separately.
- Core service interfaces and platform boundaries agreed.
- A technical decision record explains the initial Linux-based strategy.

### M2 — Demonstrable prototypes
- Reproducible desktop prototype.
- Mobile feasibility prototype or documented device target.
- First runtime proof of concept selected based on evidence.

### M3 — Sustainable community
- Multiple reviewed external contributions.
- Maintainer responsibilities and release process documented.
- Security and dependency update processes in place.

## What success means

Success is measured by reproducible builds, tested features, clear documentation, healthy reviews, and independently useful contributions—not by the number of company logos or unconfirmed partnership claims.
