# ZOS Unified Experience Specification

**Status:** Specification  
**Related:** [Cross-platform feature matrix](os-feature-matrix.md), [Platform architecture](platforms.md), [System architecture](architecture.md)

## 1. Product shape

ZOS is a shared services layer with adaptive user experiences, not one identical interface forced onto every screen.

- **ZOS Desktop:** keyboard/mouse, resizable windows, taskbar/dock, Snap Zones, Workspaces, file manager, and desktop settings.
- **ZOS Mobile:** touch-first home, app drawer, widgets, notification shade, quick controls, gestures, and mobile permission flows.
- **ZOS Tablet/Convertible:** responsive layouts, split-screen, floating/resizable windows when the host supports them, and keyboard/touch mode switching.

All shells use common design tokens, application metadata, accessibility preferences, identity/session APIs, and settings schemas.

## 2. Core services and contracts

| Service | Responsibility | Security boundary |
|---|---|---|
| App Catalogue | App metadata, icons, categories, install source, compatibility labels | Signed source metadata; never infer support from file extension |
| App Lifecycle | Launch request, foreground/background state, close and restore metadata | Delegate actual process control to host/runtime; enforce per-app policy |
| Permission Broker | Camera, microphone, location, files, notifications, clipboard, background access | Default deny for sensitive permissions; explain and record user choices |
| Notification Hub | Channels, priority, grouping, Focus suppression | App-scoped identity and revocable notification access |
| Settings Service | Shared preferences with platform-specific adapters | Validate schema, apply least privilege, support reset/export |
| Device Bridge | Paired-device discovery, file/clipboard handoff | Explicit pairing, authenticated encrypted channel, opt-in capabilities |
| Update Coordinator | OS and app update discovery, staging, rollback | Signed metadata/artifacts, atomic activation where supported, recovery path |
| Accessibility Adapter | Host screen reader, magnifier, captions, contrast and input APIs | No bypass of host accessibility or permission model |

The service APIs should be versioned and documented before multiple shells depend on them. Platform-specific code belongs behind adapters; the portable C++ core must not call Android, Win32, UIKit, or AppKit APIs directly.

## 3. Interaction requirements

### Desktop
- Launcher searchable by app, file, and setting.
- Taskbar/dock with running-app state and keyboard navigation.
- Snap Zones and multiple Workspaces.
- File manager with removable media and clear mount/eject state.
- Window management remains delegated to the selected Linux desktop/compositor until a ZOS compositor is separately justified.

### Mobile
- Touch targets, gesture navigation, responsive app catalogue.
- Widgets and quick controls only where the host platform provides safe APIs.
- Permission prompts at the point of use, with a central review/revoke screen.
- Battery-aware background work; no silent persistent tracking.

### Shared
- Search, notifications, theme, language, accessibility, and app metadata remain consistent.
- Layouts adapt; interaction patterns remain appropriate to input and screen size.
- Handoff is opt-in and reports which paired device receives data.

## 4. App compatibility labels

Every app entry must expose one of these labels:
- **Native:** built for the current ZOS host.
- **Runtime-supported:** runs through a named, versioned runtime with passing tests.
- **Experimental:** limited test only; known restrictions shown.
- **Unavailable:** no supported runtime on this device.

The catalogue must never claim iOS or macOS app support without a lawful, technically validated runtime and platform authorization.

## 5. Non-functional requirements

- Least privilege and explicit permission decisions.
- No privileged service exposed directly to untrusted app processes.
- Signed updates and rollback/recovery strategy.
- Keyboard-only and screen-reader navigation for core desktop flows.
- Touch accessibility and scalable text for mobile flows.
- Telemetry off by default unless a separately reviewed opt-in design is approved.
- Automated unit, integration, accessibility, and runtime-specific tests.

## 6. Initial acceptance criteria

1. Architecture defines shared services and platform adapters.
2. Desktop and mobile shells have separate interaction requirements.
3. App catalogue schema can represent the four compatibility labels.
4. Sensitive permissions are represented as revocable per-app grants.
5. Device Bridge requires explicit pairing and authenticated transport.
6. CI tests schema validation and policy logic without claiming host runtime support.
