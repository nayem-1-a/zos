# ZOS Cross-Platform Feature Roadmap

This roadmap converts the OS feature matrix into deliverable stages. Dates are intentionally omitted until capacity and CI baselines are known.

## Stage A — Foundation (current architecture stage)
- [ ] Approve the cross-platform feature matrix and unified experience specification.
- [ ] Define versioned app metadata and compatibility labels.
- [ ] Define permission and notification data models.
- [ ] Define platform adapter interfaces in the portable core.
- [ ] Keep Linux desktop and Android emulator prototypes accurately labelled.

## Stage B — Desktop experience
- [ ] ZOS Launcher: search apps, settings, and files.
- [ ] Taskbar/dock integration and keyboard shortcuts.
- [ ] Snap Zones and Workspaces using supported desktop APIs.
- [ ] First-run setup, appearance presets, and accessibility settings.
- [ ] Native Linux app catalogue and install-source provenance.
- [ ] Removable storage integration with safe mount/eject behavior.

## Stage C — Mobile experience
- [ ] Touch-first ZOS Home and app drawer.
- [ ] Responsive widgets and quick controls using supported Android APIs.
- [ ] Notification Hub and per-app notification settings.
- [ ] Permission dashboard and revocation flow.
- [ ] Battery-aware background task policy.
- [ ] Physical-device validation on explicitly listed hardware before support claims.

## Stage D — Compatibility runtimes
- [ ] Windows: Wine/Proton capability detection and per-app test profiles.
- [ ] Android on Linux: Waydroid host preflight, isolation, and APK lifecycle tests.
- [ ] Publish known limitations for graphics, peripherals, DRM, anti-cheat, and device-specific APIs.
- [ ] Do not promise iOS/macOS binary compatibility; continue research only.

## Stage E — Cross-device ecosystem
- [ ] Authenticated device pairing.
- [ ] Encrypted file transfer and opt-in clipboard handoff.
- [ ] Session handoff with explicit destination confirmation.
- [ ] Backup/restore with integrity verification and recovery documentation.
- [ ] Security review and threat model for every network-facing service.

## Release gates

A feature is releasable only when its implementation, tests, documentation, security review (where applicable), and target-device validation are complete. UI mock-ups and CI fixtures are not proof of a production runtime. Hardware-dependent items remain experimental until tested on physical devices.
