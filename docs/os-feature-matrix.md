# ZOS Cross-Platform Feature Matrix

**Status:** Product and architecture specification; implementation is incremental.  
**Targets:** Desktop, tablets, phones, and future convertible devices.

This document maps useful, recognizable capabilities from Windows, Android, Zorin OS, Winux-style Linux desktops, iOS, and macOS into original ZOS features. It is not a promise of binary compatibility or a claim that ZOS already implements them.

## Design principles

1. **One ZOS identity, adaptive experiences:** common accounts, settings, app catalogue, notifications, and accessibility preferences; layouts adapt to screen and input.
2. **Native first, compatibility by tested runtime:** Linux apps first on the Linux desktop base; Windows and Android apps only through separately validated runtimes. iOS/macOS apps are not promised.
3. **Privacy and user control:** explicit permissions, per-app controls, visible background activity, secure updates, and recoverable settings.
4. **Open foundations:** use documented Linux, Android, and cross-platform standards where appropriate; do not copy proprietary code, icons, names, or assets.
5. **Progressive delivery:** every feature has a status, tests, and a platform-specific acceptance criterion.

## Feature mapping

| Inspiration | Valuable capabilities | ZOS feature / adaptation | Target |
|---|---|---|---|
| Windows 10/11 | Start menu, taskbar, window snapping, virtual desktops, broad keyboard/mouse workflows, NTFS/external-drive support | ZOS Launcher, taskbar/dock modes, Snap Zones, Workspaces, keyboard shortcuts, removable-storage integration | Desktop |
| Android | Touch-first launcher, widgets, notifications, app permissions, share sheet, background task controls, ARM ecosystem | Touch Home, resizable widgets, unified notification centre, permission dashboard, ZOS Share, battery-aware task policies | Mobile + tablet |
| Zorin OS | Polished onboarding, familiar desktop layouts, accessibility, appearance switching, Linux app integration | First-run setup, switchable ZOS desktop layouts, theme/accessibility centre, native Linux app discovery | Desktop |
| Winux-style Linux experience | Familiar Windows-like desktop on Linux, simple onboarding, Wine-based Windows app integration where supported | Optional familiar layout and an explicitly labelled Windows-app compatibility centre backed by Wine/Proton validation | Desktop |
| iOS | Consistent touch interaction, strong app sandboxing, permission prompts, Focus modes, accessibility, device continuity concepts | Per-app isolation policy, contextual permissions, Focus profiles, consistent gestures, cross-device handoff where supported | Mobile + tablet + desktop |
| macOS | Spotlight-like search, Spaces, trackpad gestures, polished settings, backup/recovery, continuity workflows | ZOS Search, Workspaces, gesture navigation, unified Settings, snapshot/restore and ZOS Bridge | Desktop + mobile |

## Common ZOS capabilities

- **ZOS Launcher:** search apps, files, settings, and supported actions from one entry point.
- **ZOS Shell:** adaptive desktop dock/taskbar and mobile home experience.
- **ZOS Workspaces:** virtual desktops, task groups, and Focus profiles.
- **ZOS Control Centre:** network, display, sound, power, privacy, accessibility, and connected-device settings.
- **ZOS Notification Hub:** unified, permission-controlled notifications with per-app channels.
- **ZOS App Centre:** discover native Linux apps and supported Android/Windows runtimes; display compatibility status honestly.
- **ZOS Bridge:** opt-in file sharing, clipboard handoff, nearby-device discovery, and session continuity between paired ZOS devices.
- **ZOS Vault & Restore:** encrypted user backup options, recovery keys, and documented restore tests.
- **Accessibility Suite:** screen reader integration, magnification, high contrast, captions, reduced motion, and keyboard navigation.
- **Developer Mode:** SDK/API documentation, logs, diagnostics, and reproducible test tools.

## Compatibility boundaries

| Ecosystem | Planned route | What it does not mean |
|---|---|---|
| Linux desktop | Native packages and desktop standards | Every Linux distribution package is guaranteed |
| Windows desktop apps | Optional Wine/Proton integration, tested per application | Native Windows kernel, drivers, anti-cheat, or universal app support |
| Android apps | Android runtime/Waydroid or a native Android build, only on supported hosts | A bootable Android replacement or universal APK support |
| iOS apps | No general runtime committed | iOS apps will not simply install on ZOS |
| macOS apps | No general runtime committed | macOS frameworks, signing, or Apple hardware support are not implied |

## Status vocabulary

- **Implemented:** code exists and automated tests pass.
- **Prototype:** a limited proof of concept exists; constraints are documented.
- **Specified:** design and acceptance criteria exist; implementation is not complete.
- **Research:** feasibility is under investigation.
- **Not planned:** no supported implementation is promised.

Never promote a feature to Implemented based on a mock-up, document, or untested runtime installation.
