import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(tempfile.mkdtemp()) / "program"


def build():
    """Compile main.cpp once with the warnings the project claims to keep clean."""
    return subprocess.run(
        ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2", "-o", str(BINARY), str(ROOT / "main.cpp")],
        capture_output=True, text=True,
    )


def run(stdin_text: str):
    return subprocess.run([str(BINARY)], input=stdin_text, capture_output=True, text=True, cwd=ROOT, timeout=30)


class ProgramTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        result = build()
        if result.returncode != 0:
            raise AssertionError(f"build failed:\n{result.stderr}")

    def test_it_builds_without_warnings(self):
        self.assertTrue(BINARY.exists())

    def test_the_shipped_csv_is_read_and_summarised(self):
        result = run("\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("Codeforces Progress Tracker", result.stdout)
        self.assertIn("total", result.stdout.lower())

    def test_a_missing_file_is_reported_with_exit_code_1(self):
        result = run("no-such-file.csv\n")
        self.assertEqual(result.returncode, 1)
        self.assertIn("No problems loaded.", result.stdout)


if __name__ == "__main__":
    unittest.main()
