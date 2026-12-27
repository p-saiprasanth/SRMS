"""Compile and exercise SRMS with temporary, fictional data only."""
from pathlib import Path
import subprocess
import tempfile
import unittest


class SRMSTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.path = Path(self.tmp.name)
        self.exe = self.path / "srms"
        source = Path(__file__).resolve().parents[1] / "main.c"
        subprocess.run(["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        str(source), "-o", str(self.exe)], check=True)
        (self.path / "credentials.txt").write_text(
            "demo_admin fictional admin\n"
            "demo_staff fictional staff\n"
            "demo_guest fictional guest\n"
            "demo_other fictional unexpected\n", encoding="utf-8")

    def run_app(self, script, expected=0):
        p = subprocess.run([str(self.exe)], input=script, text=True,
                           capture_output=True, cwd=self.path, timeout=5)
        self.assertEqual(p.returncode, expected, p.stderr)
        return p.stdout

    def test_admin_full_lifecycle(self):
        out = self.run_app("demo_admin\nfictional\n1\n101\nAlice\n90\n"
                           "2\n3\n101\n4\n101\nAlice_new\n95\n3\n101\n5\n101\n2\n0\n")
        self.assertIn("Student added.", out)
        self.assertIn("Found: 101 Alice 90.00", out)
        self.assertIn("Student updated.", out)
        self.assertIn("Found: 101 Alice_new 95.00", out)
        self.assertIn("Student deleted.", out)
        self.assertEqual((self.path / "students.txt").read_text(), "")

    def test_missing_and_invalid_input(self):
        out = self.run_app("demo_admin\nfictional\n2\n3\n17\nabc\n"
                           "1\n-22\n1\n20\nPerson\nnan\n1\n20\nPerson\n101\n0\n")
        self.assertIn("No student file found.", out)
        self.assertIn("Student not found.", out)
        self.assertIn("Invalid integer.", out)
        self.assertIn("Enter a finite mark from 0 to 100.", out)
        self.assertFalse((self.path / "students.txt").exists())

    def test_role_constraints(self):
        data = self.path / "students.txt"
        data.write_text("10 Sample 9.00\n")
        out = self.run_app("demo_staff\nfictional\n5\n0\n")
        self.assertIn("Invalid choice.", out)
        out = self.run_app("demo_guest\nfictional\n2\n10\n5\n0\n")
        self.assertIn("Found: 10 Sample 9.00", out)
        self.assertIn("Invalid choice.", out)
        self.assertEqual(data.read_text(), "10 Sample 9.00\n")
        self.assertIn("Wrong login.", self.run_app("demo_other\nfictional\n", 1))

    def test_duplicate_roll_and_failed_update_preserve_data(self):
        data = self.path / "students.txt"
        original = "10 Sample 9.00\n"
        data.write_text(original)
        out = self.run_app("demo_admin\nfictional\n1\n10\n4\n10\nNew\ninvalid\n0\n")
        self.assertIn("Roll already exists.", out)
        self.assertEqual(data.read_text(), original)

    def test_overlong_login_rejected(self):
        self.assertIn("Wrong login.", self.run_app("x" * 400 + "\nfictional\n", 1))


if __name__ == "__main__":
    unittest.main()
