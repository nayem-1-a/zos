# Google Technology Evaluation Strategy

**Status:** Research plan only  
**Affiliation:** ZOS is an independent project; no Google sponsorship or partnership is implied.

## Principles

1. Use upstream projects according to their published licenses and policies.
2. Prefer documented interfaces over copying or forking large codebases without a clear need.
3. Keep optional integrations modular.
4. Measure buildability, performance, security, accessibility, and maintenance cost.
5. Do not advertise a technology as integrated until a reproducible proof of concept exists.

## Android Open Source Project (AOSP)

**Potential use:** A mobile platform foundation and a source of Android application compatibility components.

**Research questions:**
- Which AOSP release and device target can be built reproducibly?
- What hardware abstraction and vendor components are required?
- Which compatibility and distribution requirements apply?
- How will security updates be tracked?

**First deliverable:** A written feasibility study for one named reference device or emulator target. Do not claim generic smartphone support.

Official project: https://source.android.com/

## Chromium

**Potential use:** Browser technology for a future ZOS browser.

**Research questions:**
- Is embedding Chromium or distributing a Chromium-based browser the better architecture?
- Which operating systems and architectures are supported by the selected build?
- What is the ongoing security-update and build-infrastructure burden?
- Which trademarks, branding, and redistribution rules apply?

**First deliverable:** Compare a standalone browser process with an embedded engine; do not add Chromium to the core OS build prematurely.

Official project: https://www.chromium.org/

## Flutter

**Potential use:** UI framework for ZOS applications and shared app interfaces.

**Research questions:**
- What platform embedder and engine support are available for the target Linux/ARM64 environment?
- Which windowing, input, text, accessibility, and graphics interfaces must ZOS provide?
- Can the prototype run a minimal Flutter application without changing core OS assumptions?

**First deliverable:** A proof-of-concept application on a supported host platform, followed by a documented gap analysis for ZOS.

Official project: https://flutter.dev/

## Firebase

**Potential use:** Optional cloud backend for applications, account features, diagnostics with consent, or developer services.

**Research questions:**
- Which Firebase SDKs support the app's actual target platform?
- What personal data is collected and why?
- How will consent, retention, access control, and regional requirements be handled?
- Can the feature work when offline or when the service is unavailable?

**First deliverable:** A separate sample application, not a privileged operating-system dependency.

Official platform: https://firebase.google.com/

## Review checklist

Before accepting any integration, the issue or design proposal must include:
- User problem and concrete use case
- Upstream repository and exact component
- License and notice obligations
- Supported OS/CPU targets
- Build and test evidence
- Security and update model
- Performance and storage impact
- Data-flow and privacy assessment, if applicable
- Named maintainer or maintenance plan
- Removal or fallback plan
