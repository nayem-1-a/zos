# ZOS Portable Core Services

This document describes the current portable C++17 service prototypes. They are policy and schema components, not native OS integrations.

## Application Catalogue Search

The CLI exposes this primitive through `search <query>`; it is not yet a graphical launcher.

Source: `src/core/application.hpp`, `src/core/application.cpp`.

- Search matches application IDs, names and descriptions.
- Matching is case-insensitive; an empty query returns the catalogue.
- Results preserve the registered application metadata and compatibility status.

This is a portable search primitive, not a graphical Start menu, Spotlight UI or OS process launcher.

## Notification Hub

Source: `src/core/notification.hpp`, `src/core/notification.cpp`.

- Channels are scoped to an application ID.
- Apps are denied notification posting by default.
- The app policy can be granted or revoked explicitly.
- Individual channels can be enabled or disabled.
- Notifications can be listed per app and dismissed by ID.
- Unknown app/channel IDs and invalid identifiers are rejected.

The hub does not display native system notifications or enforce host operating-system permissions. Linux, Windows, Android and Apple notification adapters must be implemented and tested separately.

## Settings Store

Source: `src/core/settings.hpp`, `src/core/settings.cpp`.

- Each store carries a non-zero schema version.
- Definitions have a stable key, type, default and optional integer bounds.
- Boolean values accept only `true` or `false`.
- Integer values are parsed strictly and checked against configured bounds.
- Text values reject embedded NUL bytes.
- Unknown keys and duplicate definitions are rejected.
- Values can be read, listed and reset to defaults.

The current store is in-memory. Persistence, migration between schema versions, encryption, synchronization and GUI settings pages are not implemented.

## Workspace Manager

Source: `src/core/workspace.hpp`, `src/core/workspace.cpp`.

- Starts with one active workspace and supports create, rename, activate and remove.
- Assigns an app ID to one workspace at a time and can remove it from all workspaces.
- Rejects invalid IDs, duplicate names and removal of the active or final workspace.

This is a portable workspace-state model. It does not yet control real desktop windows, persist layouts or integrate with a compositor/window manager.

## Focus Manager

Source: `src/core/focus.hpp`, `src/core/focus.cpp`.

- Supports named focus profiles with app allowlists.
- Suppresses ordinary app notifications while a profile is active.
- Allows critical notifications only when the active profile permits them.
- Supports profile activation and deactivation.

This is a notification policy model only. It does not yet schedule focus sessions, integrate with the desktop/mobile UI, or control host notification services.

## Platform identity

The core platform identity enum distinguishes Linux, Windows, Android, iOS and macOS. This is a classification model, not an application compatibility claim. Linux is the native prototype target; other runtimes remain unavailable or experimental until a named adapter and reproducible tests prove support.

Zorin-like and Winux-like are Linux desktop experience profiles, not additional kernel/platform identities.

## Tests

CTest registers dedicated `notifications` and `settings` suites, alongside existing core, hardware, service and permission tests. A successful build/test run on each supported CI runner is required before these latest additions are considered verified.
