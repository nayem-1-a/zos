# Application registry and launch status

The C++ application registry is a catalogue of prototype entries. It is not an installed-package database and does not represent running processes.

The desktop shell's `apps` command lists these entries. The `open <app-id>` command validates an entry and reports its current platform capability.

For entries whose platform capability is marked available, the C++ prototype currently selects the metadata entry only. It does not create a process, load an executable, open a graphical window, or run application code. The shell says this explicitly so that a catalogue lookup is not confused with real application execution.

The first graphical desktop image separately provides freedesktop launch entries:
- `zos-files.desktop` starts Thunar.
- `zos-terminal.desktop` starts Xfce Terminal.
- `zos-app-launcher.desktop` starts Xfce App Finder.

These are standard Linux desktop launchers managed by the Xfce session. They do not yet connect the C++ registry to a general ZOS process supervisor.

Windows and Android entries remain compatibility previews and are rejected as unavailable. Apple support remains research-only. Future launch support must be implemented through explicit, platform-specific runtime adapters with package validation, permission boundaries, process supervision, and security review.
