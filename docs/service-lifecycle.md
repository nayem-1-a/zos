# Core service lifecycle

ZOS 0.4 introduces a small, testable service-registry foundation.

## Scope

The current `ServiceRegistry` stores service identifiers, display names, and
lifecycle metadata. It supports registration and state transitions:

`registered -> running -> stopped -> running`

Identifiers are restricted to letters, digits, hyphens, underscores, and
periods. Duplicate identifiers and invalid transitions are rejected.

## Important limitation

This is a user-space metadata model. Calling `startService` changes the
in-memory state only; it does not launch a process, gain privileges, create
systemd units, or manage operating-system services. Those capabilities need
a separately designed privileged service host, IPC protocol, authorization
model, crash handling, and platform-specific backends.

## Build and test

The service tests are part of CTest:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The API is intentionally small so later work can add dependency ordering,
health reporting, restart policy, and platform adapters without pretending
those facilities exist today.
