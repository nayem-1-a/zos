# ZOS — Platform Architecture

**Project:** ZOS  
**Current prototype:** 0.5  
**Targets:** Desktop and Mobile

## 1. Project Goal

ZOS aims to provide a unified operating-system ecosystem across desktop and mobile devices. This is a long-term goal, not a claim that every platform or application format currently runs.

## 2. Desktop Target

The first desktop image is based on Debian 13 (Trixie), x86_64, with Xfce and an X11 session. It reuses the Linux kernel and Debian's device drivers and package infrastructure. The ZOS graphical milestone adds freedesktop launch entries for the file manager, terminal, and application launcher. It is not a custom compositor or kernel.

## 3. Mobile Target

The first mobile feasibility target is the Android Emulator Pixel 2 profile with Android 15 / API 35 and an ARM64-v8a system image. The repository contains an Android Activity prototype and a C++17 JNI library to test the shared native-code boundary.

This is an Android application running inside Android, not a ZOS mobile operating system. No physical phone bootloader, kernel, radio, camera, or vendor driver is modified. Physical-device support remains unvalidated.

## 4. Shared Components

Desktop and mobile may share:
- Portable C++17 libraries and stable APIs.
- Application metadata schemas.
- Serialization and validation code.
- Platform-neutral service interfaces.

They cannot assume identical:
- Process and application lifecycles.
- Permission and identity models.
- Graphics, input, and windowing APIs.
- Device drivers, radio, power, and sensor interfaces.
- Package signing and update mechanisms.

## 5. Application Compatibility Strategy

### Linux
Native Linux applications are the first integration target. Debian APT/dpkg remains responsible for the base system; Flatpak is being evaluated for optional sandboxed desktop apps.

### Windows
Wine/Proton are optional candidates. A tiny Windows PE console fixture is used to test Wine in CI; that does not certify arbitrary Windows applications. See [runtime feasibility](runtime-feasibility.md).

### Android
The mobile Android Activity validates an app shell and native C++ library. Waydroid is a separate Linux-host integration candidate; its binder, Wayland, image, and container prerequisites must be met before an isolated APK launch test.

### Apple
macOS/iOS compatibility remains research-only. ZOS makes no claim to run Apple application bundles.

## 6. CPU Architecture

The first desktop image targets x86_64. The mobile emulator app builds ARM64-v8a and x86_64 native libraries. This does not establish support for all ARM64 phones or boards; each boot chain, kernel, driver set, and release needs separate validation.

## 7. Development Priorities

1. Keep the shared C++ prototype portable and tested.
2. Verify the Debian-based desktop image and Xfce session.
3. Validate the Android emulator app on the named ARM64 reference target.
4. Test Wine with a small isolated fixture and document per-app limitations.
5. Run a Waydroid container and APK test on a supported Linux/Wayland host.
6. Expand hardware, security, and release testing only with reproducible evidence.

## 8. Current Status

The C++17 code remains a host-side prototype. The desktop image and Android app have separate build workflows. Wine's small console test is a narrow compatibility proof; Waydroid and physical mobile OS boot remain unverified.

**ZOS — One OS. All Apps. One Ecosystem.**
