# ZOS graphical desktop shell (first milestone)

## Toolkit and display protocol decision

The first ZOS graphical milestone uses the Debian 13 Xfce desktop session:

- **UI toolkit:** GTK 3, used by the selected Xfce components.
- **Display protocol:** X11 for the initial reference image. Xfce's window manager is responsible for window creation, focus, movement, resizing, minimization, and closing.
- **Application launcher:** Xfce App Finder (`xfce4-appfinder`).
- **File manager:** Thunar.
- **Terminal:** Xfce Terminal.
- **Login/session:** LightDM starts the Xfce session.

This reuses a maintained, accessible desktop environment instead of introducing a new window manager. It is an initial ZOS desktop shell composition, not a custom ZOS compositor. A Wayland session can be evaluated separately after the first bootable image is stable.

## Minimum reference requirements

The initial supported VM profile is x86_64, 2 virtual CPU cores, 2 GiB RAM, 12 GiB virtual disk, and a 1024x768 display. Physical requirements vary with graphics drivers and hardware. These are project smoke-test targets, not universal hardware guarantees.

## ZOS application entries

The image installs standard freedesktop `.desktop` entries:

- **ZOS Files** launches `thunar`.
- **ZOS Terminal** launches `xfce4-terminal`.
- **ZOS Application Launcher** launches `xfce4-appfinder`.

These entries are visible in the Xfce application menu and can be launched through the desktop menu, keyboard search, or `gtk-launch zos-files`, `gtk-launch zos-terminal`, and `gtk-launch zos-app-launcher`.

The C++ application registry remains descriptive metadata; it does not itself start GUI processes yet.

## Keyboard navigation and accessibility

- The launcher can be opened from the Xfce menu and searched using the keyboard.
- Applications can be selected and launched without a mouse.
- Xfce/GTK provides standard focus traversal, keyboard activation, and accessibility metadata through AT-SPI where supported.
- Window management shortcuts and focus behavior are provided by Xfwm4.
- Individual applications remain responsible for their own accessible labels and workflows.

## Automated component checks

Run:

```sh
python3 -m unittest discover -s tests -p 'test_desktop_entries.py' -v
```

The test validates desktop entry structure and expected launch targets. It is not a graphical UI automation test.

## Manual smoke test

1. Boot the ZOS live ISO in QEMU with a display and at least 2 GiB RAM.
2. Sign in to the Xfce session.
3. Open the applications menu and start **ZOS Application Launcher**.
4. Search for and launch **ZOS Files**; verify a Thunar window appears.
5. Launch **ZOS Terminal**; verify an Xfce Terminal window appears.
6. Move, resize, minimize, restore, and close both windows.
7. Repeat the launcher flow using keyboard navigation only.

A successful desktop smoke test must be recorded from an actual booted image before Issue #10 is closed.
