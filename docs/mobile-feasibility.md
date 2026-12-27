# ZOS mobile feasibility prototype

## Reference target

The first mobile reference target is the **Android Emulator, Pixel 2 device profile, Android 15 / API 35, Google APIs, ARM64-v8a system image**. This is a documented emulator target, not a claim that ZOS boots on arbitrary Android phones.

The repository prototype is a small Android application that reports device model, Android API level, supported ABIs, touchscreen availability, network transport, and successful loading of a C++17 native library. It validates an Android app shell and a shared native-code boundary. It does not replace Android, flash a phone, boot a ZOS kernel, or provide a mobile OS.

## Reproduction

Requirements:

- Android Studio with Android SDK Platform 35.
- Android NDK 27.2.12479018.
- CMake 3.22.1.
- JDK 17 and Gradle 8.9.
- An ARM64-capable Android Emulator host for the ARM64-v8a image.

Build from the repository root:

```sh
cd mobile/android
gradle :app:assembleDebug
```

APK output:

```
mobile/android/app/build/outputs/apk/debug/app-debug.apk
```

Create an Android Virtual Device with the Pixel 2 hardware profile and the API 35 Google APIs ARM64-v8a system image. Start the emulator, then:

```sh
adb install -r app/build/outputs/apk/debug/app-debug.apk
adb shell am start -n org.zos.mobile/.MainActivity
```

The app should show device, ABI, touch, network, and native-library status. Use the refresh button after changing network state.

## Boot, graphics, input, network, and update constraints

| Area | Current feasibility result |
|---|---|
| Boot | Android's existing emulator boot chain starts the reference target; ZOS does not boot as an OS |
| Graphics | Native Android Activity UI; GPU acceleration depends on emulator/host |
| Input | Touchscreen and keyboard events are supplied by Android |
| Networking | Reports the active Android network transport; does not configure radio firmware |
| Updates | APK update/install is managed by Android; no ZOS OTA mechanism exists |

## Shared vs platform-specific interfaces

Can be shared after API stabilization:
- C++17 portable libraries and data models.
- Application metadata schema.
- Serialization and validation code.
- Platform-neutral service interfaces.

Must remain platform-specific:
- Android Activity lifecycle, permissions, notifications, and package signing.
- Linux desktop session, display server, window management, device nodes, and package integration.
- Bootloader, kernel, drivers, radio, camera, sensors, and power management.

## Support matrix

| Target | Build status | Runtime/boot status |
|---|---|---|
| Android Emulator Pixel 2 / API 35 / ARM64-v8a | CI APK build configured | Manual emulator run required |
| Physical Android phones | Not validated | Not supported as a ZOS OS |
| ARM64 Linux desktop | Not validated | Not in this milestone |
| x86_64 Linux desktop image | Separate live-image milestone | QEMU validation tracked by Issue #9 |

Do not claim broad smartphone compatibility from this single emulator prototype. A real device target requires a named model, unlock/bootloader policy, kernel and vendor tree, graphics, touch, cellular, camera, sensor, suspend, and update testing.
