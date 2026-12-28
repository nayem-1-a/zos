# Windows and Android application runtime feasibility

## Scope and decision

ZOS evaluates application runtimes as separate, optional integrations. A file extension is not a compatibility guarantee. The initial investigation covers Wine for Windows applications on Linux and Waydroid for Android applications on Linux.

No runtime is enabled merely because its executable is installed. The current C++ runtime capability API intentionally continues to report Windows and Android as unavailable until an integration passes launch, lifecycle, security, and compatibility tests.

## Wine / Proton

Wine translates Windows API calls to host operating-system interfaces; it is not a Windows virtual machine and does not guarantee every Windows application works. Proton layers gaming-focused patches and components on Wine and is not a general-purpose guarantee for arbitrary Windows software.

### Isolated proof of concept

The CI workflow compiles two controlled fixtures using MinGW-w64 and executes them with Wine in the hosted Linux runner:

- A console PE fixture verifies basic process startup and output.
- A Win32 GUI fixture creates a native window; an Xvfb/xdotool smoke test verifies that the window appears and closes cleanly.

These are runtime integration checks, not third-party application compatibility certification. They do not install or execute downloaded Windows applications.

Manual reproduction on Debian/Ubuntu:

```sh
sudo apt-get install --yes wine wine64 gcc-mingw-w64-x86-64
x86_64-w64-mingw32-gcc tests/runtime-fixtures/wine-hello.c -o /tmp/zos-wine-hello.exe
WINEDEBUG=-all wine /tmp/zos-wine-hello.exe
```

The expected output is `ZOS Wine fixture OK`. This proves only that a simple PE console program can run in that specific Wine environment.

## Waydroid

Waydroid runs an Android userspace in a Linux container and depends on compatible kernel features (including binder support), graphics/session integration, and an Android image. It is not an APK compatibility layer that can be safely enabled by copying an APK into the ZOS app catalogue.

A Waydroid proof-of-concept host must provide:
- A supported Linux kernel with binder support and usable binder devices.
- A supported Wayland desktop session.
- A compatible Waydroid image and container service.
- A dedicated unprivileged test account and isolated test data.
- A reversible test procedure that does not alter the host's normal package database.

The repository includes `scripts/test-waydroid-apk.sh`. After installing and starting Waydroid using the host's documented setup, run:

```sh
bash scripts/test-waydroid-apk.sh /path/to/app-debug.apk
```

The script checks for a Wayland session, binder device, and a running Waydroid session before installing and launching only the ZOS mobile preview APK (`org.zos.mobile`). It does not invoke sudo or modify the host package database. Record the Linux kernel, Waydroid image, and APK version if the app launches.

The GitHub-hosted CI runner is not a supported Waydroid test host: it does not provide the required Android container kernel/device/session setup. The CI probe reports missing prerequisites rather than claiming success. A real Waydroid boot and APK launch must be recorded manually on a supported host before marking this runtime as validated.

## Probe

Run:

```sh
python3 scripts/probe-compat-runtimes.py
```

The JSON output reports Wine executable/version and Waydroid executable, binder-device, and Wayland-session availability. It is a prerequisite probe, not a compatibility certification.

## Security, licensing, updates, and performance

| Dimension | Wine / Proton | Waydroid |
|---|---|---|
| Isolation | Wine processes share the Linux user/session security boundary; use a dedicated unprivileged account and separate data | Container plus binder/graphics integration; requires careful host permissions |
| Trust | Windows app publisher/signature checks remain necessary; Wine does not make untrusted binaries safe | Android APK signatures and package provenance remain necessary |
| Licensing | Wine is LGPL; Proton and bundled components have their own licenses; Windows application licenses still apply | Waydroid and Android image components have distinct open-source/proprietary licensing; image provenance must be reviewed |
| Updates | Update Wine/Proton and Windows apps independently | Update Waydroid images, Android security patches, and APKs independently |
| Performance | Near-native for some apps; API gaps, graphics translation, and CPU architecture matter | Depends on kernel, binder, graphics, host Wayland, and Android image |
| Compatibility gaps | Drivers, anti-cheat, DRM, .NET, UWP, services, and app-specific APIs | Google Play services, hardware-backed DRM, telephony, sensors, camera, graphics, and app integrity checks |

## Compatibility matrix

| Runtime | Probe | CI PoC | Real application support |
|---|---|---|---|
| Wine | Host executable/version | Tiny PE console fixture | Not certified; per-app testing required |
| Proton | Package/version research | Not in CI | Gaming-focused; not enabled |
| Waydroid | Binary + binder + Wayland prerequisites | Not possible on generic hosted runner | Scripted manual boot/session and ZOS APK launch; not yet run |
| Native Linux | Debian package/session | Existing Linux build | First integration target |

## Explicit non-goals

- No arbitrary downloaded application is executed by CI.
- No compatibility runtime is silently enabled in the C++ capability registry.
- No privileged container or host system package database is modified by the fixture tests.
- macOS/iOS compatibility is not part of this issue and remains a separate legal and technical research topic.
