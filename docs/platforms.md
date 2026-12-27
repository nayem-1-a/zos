# ZOS — Platform Architecture

**Project:** ZOS  
**Version:** 0.3.0  
**Target:** Desktop and Mobile

## 1. Project Goal

ZOS aims to provide one unified operating system ecosystem across desktop and mobile devices.

## 2. ZOS Desktop

Target devices:
- Desktop computers
- Laptops
- x86_64 hardware
- ARM64 hardware

Foundation:
- Linux kernel
- ZOS desktop environment
- Hardware abstraction layer
- Universal application runtime

## 3. ZOS Mobile

Target devices:
- Smartphones
- Tablets
- ARM64 hardware

Foundation:
- Android-compatible Linux kernel environment
- ZOS mobile interface
- Touchscreen support
- Mobile hardware integration

## 4. Shared Components

Desktop and Mobile will share:
- ZOS Core libraries
- System service interfaces
- Security architecture
- Application metadata
- Package management concepts
- Developer tools

## 5. Application Compatibility

### Desktop
- Native Linux applications
- Windows compatibility through Wine
- Android applications through Waydroid where supported

### Mobile
- Android application compatibility
- Native ZOS applications
- Future cross-platform application support

## 6. CPU Architecture

Initial architectures:
- x86_64
- ARM64

Each architecture will have separate build configurations.

## 7. Development Priorities

1. Shared ZOS Core
2. Desktop prototype
3. Mobile prototype
4. Universal runtime
5. Unified application ecosystem

## 9. Prototype Status

The current desktop prototype supports hardware detection, system status,
application registration, runtime capability reporting, and interactive shell
commands. Real desktop window management, Android, Windows, Apple, and mobile
runtime integrations remain future implementation work.

## 8. Long-Term Vision

One unified ecosystem for desktop and mobile computing.

**ZOS — One OS. All Apps. One Ecosystem.**
