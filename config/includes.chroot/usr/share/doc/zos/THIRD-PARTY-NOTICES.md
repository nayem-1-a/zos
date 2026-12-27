# ZOS live image — third-party notices

ZOS is an independent project. This image is assembled from Debian packages and does not imply Debian sponsorship or endorsement.

## Base system

- **Debian 13 (Trixie):** Debian Free Software Guidelines-compliant packages from the `main` archive component.
- **Linux kernel:** Debian's `linux-image-amd64` package and its selected kernel image; the Linux kernel is distributed under the licenses identified in its source tree, principally GPL-2.0-only.
- **Xfce, LightDM, NetworkManager and other packages:** Each component retains its own copyright and license.

## Where to find complete notices

Debian package copyright and license metadata is installed in the image under:

```
/usr/share/doc/<package-name>/copyright
```

The authoritative notices are the files shipped by the corresponding Debian packages. Do not assume that the ZOS repository license changes the license of a third-party component.

## Exclusions

The default image is configured to use Debian's `main` archive component only. Debian's `contrib` and `non-free` components, non-free firmware, proprietary drivers, and proprietary applications are not intentionally included.
