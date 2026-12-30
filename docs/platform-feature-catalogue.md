# ZOS Platform Feature Catalogue

**Status:** Detailed product specification; items are not implemented unless explicitly marked otherwise.  
**Scope:** Windows, Android, Zorin OS, Winux-style Linux, iOS, and macOS inspiration mapped to an independent ZOS design.

## 1. Platform model and terminology

These names do not all describe the same kind of platform:

- **Windows** is an operating system and application ecosystem.
- **Android** is a mobile operating system and application ecosystem.
- **Zorin OS** is a Linux distribution with a polished desktop and familiar layout options.
- **Winux-style experience** means a Windows-familiar Linux desktop plus optional Wine integration; it is not a separate OS kernel or Windows implementation.
- **iOS** is Apple's mobile operating system and controlled application ecosystem.
- **macOS** is Apple's desktop operating system and application ecosystem.

ZOS therefore separates host/platform adapters from optional desktop experience profiles. Zorin-like and Winux-like layouts are profiles that can run on the Linux desktop foundation; they are not separate kernel targets. iOS and macOS inspiration does not imply that Apple apps or Apple system components can run on ZOS.

## 2. Feature catalogue

Status meanings: **Prototype** = limited code exists; **Specified** = design exists; **Research** = feasibility or licensing work required; **Not supported** = no implementation or compatibility claim.

### Windows-inspired desktop

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| Start menu | Searchable ZOS Launcher with apps, files, settings and actions | Specified | UI test: search, filter, keyboard navigation, launch |
| Taskbar | Panel with pinned, running and grouped apps | Prototype/specification split | Session test verifies app state and focus |
| Window snapping | Snap Zones and keyboard-driven tiling | Specified | Multi-window geometry and keyboard tests |
| Virtual desktops | ZOS Workspaces with named spaces | Specified | Create/switch/move/restore workspace tests |
| File Explorer | ZOS Files with locations, search, mounts and safe eject | Prototype | File operations, permission and removable-media tests |
| Notifications | Grouped, per-app notification hub | Specified | Channel, grouping, permission and dismissal tests |
| Settings | Searchable settings and device pages | Specified | Schema validation and adapter tests |
| NTFS/external drives | Linux filesystem drivers and safe mount policy | Research/host-dependent | Read/write/eject matrix on named filesystems/devices |
| Windows applications | Wine/Proton adapter with per-app profiles | Experimental | Named app, Wine/Proton version, host and repeatable test |
| Windows drivers/services | No general compatibility promise | Not supported | Requires independent kernel/driver architecture; not a user-space Wine feature |

### Android-inspired mobile and tablet

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| Home screen/app drawer | Touch-first ZOS Home and app catalogue | Specified; Android app shell prototype exists | Emulator and physical-device UI tests |
| Widgets | Resizable, permission-scoped widgets | Specified | Lifecycle, resize, privacy and battery tests |
| Quick Settings | Quick Controls for network/display/sound/power | Specified | Host adapter tests; unavailable controls clearly disabled |
| Notification shade | Notification Hub with channels and actions | Specified | Permission, grouping, action and background tests |
| Share sheet | ZOS Share targets for files/text/links | Specified | MIME/type routing and access-scope tests |
| App permissions | Per-app permission dashboard and revocation | In-memory policy prototype | Host-enforced grant/revoke tests per platform |
| Background tasks | Battery-aware scheduled work | Specified | Doze/suspend, quotas and cancellation tests |
| ARM ecosystem | ARM64 build and named device profiles | Emulator prototype | ABI, device, graphics, input, power and update validation |
| APK execution on Linux | Optional Waydroid integration | Experimental | Binder/Wayland preflight plus isolated install/launch test |
| Android replacement boot | Device-specific ZOS image | Research | Named device, boot chain, kernel/BSP, drivers and recovery proof |

### Zorin OS-inspired experience

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| First-run onboarding | Guided language, network, privacy and accessibility setup | Specified | Fresh-profile end-to-end test |
| Desktop layout presets | Familiar, classic, touch-friendly and compact profiles | Specified | Profile switching preserves settings and session |
| Appearance | Themes, accent, light/dark and wallpaper controls | Specified | Settings persistence and contrast checks |
| Accessibility | Scalable text, high contrast, reduced motion, keyboard and screen-reader support | Partially specified | Automated accessibility checks plus manual screen-reader test |
| Linux integration | Native package and desktop-entry discovery | Prototype | Install/source metadata and launcher tests |
| Migration | Import selected user preferences/files from supported sources | Research | Explicit preview, user consent and rollback tests |

### Winux-style Linux experience

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| Windows-familiar desktop | Optional ZOS layout profile, not a Windows clone | Specified | Profile and usability tests |
| Wine integration | Isolated compatibility centre with per-app status | Experimental | Per-app launch/lifecycle/security test |
| Windows file association | User-confirmed mappings to named runtime | Specified | Safe association, untrusted-file and uninstall tests |
| Linux package support | Debian package base; evaluate Flatpak for user apps | Existing base / further work | Signed source, update and rollback tests |
| Gaming support | Optional Proton evaluation | Research | Named game, GPU, driver, Proton and anti-cheat result |
| Native Windows system APIs | Not promised | Not supported | Wine does not provide Windows kernel/driver equivalence |

### iOS-inspired interaction and privacy

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| App sandboxing | Per-app data and process isolation using host facilities | Specified | Threat model and adversarial isolation tests |
| Contextual permission prompts | Ask at point of use; explain purpose | In-memory policy prototype | Host enforcement, denial and revocation tests |
| Focus modes | Schedules and user-defined notification/app profiles | Specified | State transition and notification suppression tests |
| Consistent gestures | Shared gesture vocabulary adapted to device | Specified | Touch/trackpad tests and accessibility alternatives |
| App lifecycle | Explicit foreground/background/restore states | Specified | Process lifecycle and resource policy tests |
| Continuity | Opt-in handoff between paired ZOS devices | Specified | Authenticated pairing, encrypted transfer and consent tests |
| iOS app execution | No general iOS runtime | Not supported | Apple platform restrictions and technical feasibility prevent a compatibility claim |

### macOS-inspired desktop and ecosystem

| Feature | ZOS adaptation | Current status | Acceptance evidence |
|---|---|---|---|
| Spotlight | ZOS Search across apps, files, settings and indexed content | Specified | Search relevance, permissions and latency tests |
| Dock | Configurable dock/taskbar modes | Specified | Pin, launch, focus, minimize and keyboard tests |
| Spaces | ZOS Workspaces and per-space app grouping | Specified | Workspace lifecycle and window placement tests |
| Trackpad gestures | Configurable gestures with keyboard alternatives | Specified | Hardware-specific input tests |
| Unified Settings | Searchable settings backed by versioned schemas | Specified | Migration, validation and reset tests |
| Backup/restore | ZOS Vault snapshots and verified restore flow | Specified | Integrity, encryption, recovery and restore drill |
| Continuity | Paired-device file/clipboard/session handoff | Specified | Authenticated encrypted channel and opt-in tests |
| macOS app execution | No general macOS runtime | Not supported | No claim for Mach-O, AppKit, signing or Apple services |

## 3. Shared ZOS services

The six inspiration sets converge on these independent ZOS services:

1. **ZOS Shell:** adaptive desktop, tablet and mobile shells.
2. **ZOS Launcher and Search:** portable case-insensitive app catalogue search prototype; file/settings/action search and graphical UI remain pending.
3. **ZOS Window & Workspace Manager:** portable workspace-state prototype; real window placement, snapping and compositor integration remain pending.
4. **ZOS Files:** local files, removable storage, sharing and mount state.
5. **ZOS Control Centre:** display, network, audio, power, privacy and accessibility.
6. **ZOS Notification Hub:** channels, grouping, priority and Focus suppression.
7. **ZOS App Centre:** provenance, install source, updates and honest compatibility labels.
8. **ZOS Permission Broker:** app-scoped permissions with host-enforced revocation.
9. **ZOS Runtime Manager:** native Linux first; optional Wine/Proton and Waydroid adapters.
10. **ZOS Bridge:** authenticated device pairing and opt-in transfer/handoff.
11. **ZOS Vault:** encrypted backup, integrity checks and restore.
12. **ZOS Accessibility:** screen reader, magnification, captions, contrast, text scaling and input alternatives.
13. **ZOS Developer Platform:** documented SDK, diagnostics, logs and reproducible test tools.

## 4. Compatibility and legal boundaries

- Reimplement behavior using original ZOS code and documented standards; do not copy proprietary source, artwork, icons, branding or protected system components.
- Keep third-party licenses and notices. Review each dependency and runtime before distribution.
- Windows applications may work through Wine/Proton only when tested individually. This does not provide Windows drivers, kernel services, UWP guarantees or anti-cheat compatibility.
- Android applications on Linux require a supported Waydroid host and image. The existing Android app prototype is not a ZOS mobile OS.
- Zorin-like and Winux-like experiences are Linux desktop profiles, not separate operating systems or kernels.
- iOS/macOS inspiration is limited to design and privacy concepts. No general Apple application compatibility is promised.
- Every app entry must use Native, Runtime-supported, Experimental or Unavailable. Runtime-supported requires a named runtime/version and passing test evidence.

## 5. Delivery order

### Foundation
- Stabilize app metadata, compatibility labels and platform profile schema.
- Define versioned service interfaces and host adapter contracts.
- Extend permission policy to host-enforced adapters.
- Define notification, settings and lifecycle contracts.

### Desktop
- Deliver Launcher/Search, dock/taskbar, Workspaces and Snap Zones.
- Add Zorin-like onboarding, layout presets and accessibility centre.
- Add Files/removable-storage behavior and package provenance.
- Add optional Winux-style layout and Wine app profiles.

### Mobile/tablet
- Deliver touch Home, app drawer, quick controls, notifications and widgets.
- Add permission dashboard and battery-aware task policy.
- Validate the named Android emulator and then named physical hardware.
- Keep Android OS replacement separate from the Android-hosted app prototype.

### Shared ecosystem
- Deliver authenticated pairing, encrypted file transfer and opt-in clipboard/session handoff.
- Deliver encrypted backup and a tested restore/recovery process.
- Complete security, accessibility, upgrade and cross-device tests.

### Apple-inspired research
- Deliver ZOS-native Focus, privacy, gestures, search and continuity concepts.
- Keep iOS/macOS binary compatibility out of supported scope unless a lawful, technically validated path is established.

## 6. Release rule

A feature is complete only when code, automated tests, documentation, security review where relevant, and target-device validation all pass. A specification, mock-up, build-only CI job or compatibility preview is not production support. Update the feature matrix and issue evidence with exact test runs before changing a status.
