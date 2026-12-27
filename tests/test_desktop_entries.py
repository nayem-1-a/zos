import configparser
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
APPLICATIONS = (
    ROOT / "config/includes.chroot/usr/share/applications"
)

EXPECTED = {
    "zos-files.desktop": ("ZOS Files", "thunar"),
    "zos-terminal.desktop": ("ZOS Terminal", "xfce4-terminal"),
    "zos-app-launcher.desktop": (
        "ZOS Application Launcher",
        "xfce4-appfinder",
    ),
}


class DesktopEntryTests(unittest.TestCase):
    def test_required_entries_exist_and_have_launch_targets(self):
        for filename, (name, executable) in EXPECTED.items():
            with self.subTest(filename=filename):
                path = APPLICATIONS / filename
                self.assertTrue(path.is_file(), f"Missing {path}")
                parser = configparser.ConfigParser(interpolation=None)
                parser.read(path, encoding="utf-8")
                entry = parser["Desktop Entry"]
                self.assertEqual(entry["Type"], "Application")
                self.assertEqual(entry["Name"], name)
                self.assertEqual(entry["Exec"], executable)
                self.assertEqual(entry["Terminal"].lower(), "false")
                self.assertEqual(entry["StartupNotify"].lower(), "true")


if __name__ == "__main__":
    unittest.main()
