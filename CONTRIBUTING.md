# Contributing to ZOS

Thank you for your interest in ZOS. Contributions are welcome from developers, students, researchers, and open-source communities.

## Project status

ZOS is an early-stage project. The current repository contains a C++17 desktop prototype; it is **not yet a bootable operating system**. Android, Windows, and Apple compatibility are research goals, not currently working runtimes.

## Before starting

1. Read [the architecture](docs/architecture.md), [platform plan](docs/platforms.md), and [collaboration roadmap](docs/collaboration-roadmap.md).
2. Search existing issues and pull requests before opening a new one.
3. For a substantial change, open an issue first to discuss the design and scope.
4. Keep changes focused and explain the user or developer problem they solve.

## Development setup

Requirements:
- CMake 3.16 or newer
- A C++17 compiler
- Git

Build and test:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## License for contributions

The original ZOS code is licensed under [GPL-2.0-or-later](LICENSE). Contributors retain copyright in their contributions, and by submitting code for inclusion they agree to make that contribution available under GPL-2.0-or-later, unless a separate written agreement says otherwise. Only submit work you wrote or are authorized to contribute. Disclose copied or third-party code and its license; do not assume the ZOS license replaces a dependency's license.

## Pull request process

1. Create a feature branch from `main`.
2. Make a small, focused change.
3. Add or update tests and documentation where appropriate.
4. Run the build and test commands above.
5. Open a pull request using the repository template.
6. Explain what changed, why it changed, how it was tested, and any known limitations.

Do not merge your own change unless the repository maintainers have explicitly authorized that workflow. The project owner reviews and approves changes before they enter `main`.

## Engineering expectations

- Preserve existing working behavior unless a change is explicitly intended.
- Do not claim a compatibility runtime works unless it has been implemented and tested.
- Prefer portable C++17 and clear interfaces.
- Treat security, isolation, accessibility, and maintainability as design requirements.
- Do not commit credentials, private keys, tokens, personal data, generated build directories, or proprietary third-party code.
- Respect the licenses and attribution requirements of all dependencies and copied material.

## Communication

Be respectful, constructive, and specific. Follow the project's Code of Conduct. For security vulnerabilities, follow [SECURITY.md](SECURITY.md) rather than opening a public issue.

## Google and other third-party participation

ZOS is an independent community project. Mentioning Google technologies or inviting engineers to review the project does not mean Google sponsors, endorses, owns, or participates in ZOS. Contributions from employees of any organization must follow that organization's policies and the contributor's own authorization.
