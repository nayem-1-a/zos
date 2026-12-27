# ZOS License Decision

**Decision:** GNU General Public License v2.0 or any later version  
**SPDX identifier:** `GPL-2.0-or-later`  
**Status:** Selected for original ZOS code

## Why this license

ZOS is intended to be an open, community-developed operating-system project. GPL-2.0-or-later allows people to use, study, modify, and redistribute covered code while requiring distributed modified/derivative versions of covered work to preserve the license and applicable source-code obligations.

The choice is also compatible with the licensing direction of a Linux-based system. The Linux kernel itself is licensed GPL-2.0-only; see the Linux kernel's official licensing rules: https://www.kernel.org/doc/html/latest/process/license-rules.html

Important clarification: merely running independent user-space software on Linux does not automatically require that software to use GPL. GPL-2.0-or-later is the ZOS project's selected license for its own original code, not a claim that the kernel forces every ZOS component to use it.

## Scope and third-party components

- The root `LICENSE` file contains the complete GPL-2.0-or-later terms for original ZOS code, unless a file has a different explicit notice.
- Linux kernel source and any other third-party component keep their own copyright notices and licenses.
- Do not copy code from another project into ZOS until its license and compatibility have been reviewed.
- A future ZOS distribution must include required third-party notices and comply with the corresponding source-code and redistribution obligations.
- The current CMake build declares no external library dependencies. This is only a review of the current prototype; future dependencies and imported code must be checked individually.

## Contributor terms

Contributors retain copyright in their own contributions. By submitting a contribution intended for inclusion in ZOS, contributors agree that their contribution is offered to the project under GPL-2.0-or-later, unless a different written agreement is made with the project maintainers. Contributors must have the right to submit the code and must identify third-party material and its license.

## Future review

Review the licensing of each new runtime, kernel integration, driver, library, application framework, and bundled binary before redistribution. If ZOS later adopts components with different licenses, document their boundaries and notices rather than assuming the repository-level license overrides them.

This decision record is project documentation, not legal advice.
