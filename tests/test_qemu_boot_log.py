import importlib.util
import pathlib
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
MODULE_PATH = ROOT / "scripts/check-qemu-boot-log.py"
SPEC = importlib.util.spec_from_file_location("check_qemu_boot_log", MODULE_PATH)
MODULE = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(MODULE)


class QemuBootLogTests(unittest.TestCase):
    def test_accepts_kernel_start_marker(self):
        self.assertTrue(MODULE.has_boot_marker("Linux version 6.12.0-test"))

    def test_accepts_systemd_process_marker(self):
        self.assertTrue(MODULE.has_boot_marker("[  OK  ] systemd[1] running"))

    def test_accepts_ansi_colored_sysinit_target(self):
        log = "\x1b[1;32mReached target\x1b[0m Basic System.\n"
        log += "\x1b[1;32mReached target sysinit.target\x1b[0m\n"
        self.assertTrue(MODULE.has_boot_marker(log))

    def test_accepts_login_prompt(self):
        self.assertTrue(MODULE.has_boot_marker("Starting services...\nzos-live login:\n"))

    def test_rejects_unrelated_or_incomplete_log(self):
        self.assertFalse(MODULE.has_boot_marker("Starting kernel...\nLoading initramfs..."))

    def test_cli_reads_log_and_returns_success(self):
        with tempfile.TemporaryDirectory() as directory:
            log_path = pathlib.Path(directory) / "serial.log"
            log_path.write_text("\x1b[32mReached target sysinit.target\x1b[0m\n")
            self.assertEqual(MODULE.main(["check-qemu-boot-log.py", str(log_path)]), 0)


if __name__ == "__main__":
    unittest.main()
