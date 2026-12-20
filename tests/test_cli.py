"""Build the CLI once, then exercise it in isolated working directories."""
from pathlib import Path
import os
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
EXAMPLE = (ROOT / 'examples/semester.txt').read_text(encoding='utf-8').splitlines()[:-1]


class CalculatorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory()
        cls.binary = Path(cls.build.name) / 'calculator.exe'
        subprocess.run([os.environ.get('CXX', 'g++'), '-std=c++17', '-Wall', '-Wextra',
                        '-Wpedantic', '-Werror', str(ROOT / 'src/main.cpp'),
                        '-o', str(cls.binary)], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def run_cli(self, *lines, cwd=None):
        with tempfile.TemporaryDirectory() as tmp:
            return subprocess.run(
                [str(self.binary)], input='\n'.join(map(str, lines)) + '\n',
                text=True, cwd=cwd or tmp, capture_output=True, timeout=5, check=True
            ).stdout

    def test_weighted_gpa(self):
        out = self.run_cli(*EXAMPLE, 0)
        for expected in ('Data Structures', 'Total credits: 8.00',
                         'Quality points: 29.90', 'Semester GPA: 3.74'):
            self.assertIn(expected, out)

    def test_grade_boundaries(self):
        out = self.run_cli(1, 2, 'A', 4, 3, 'B', 0, 1, 0)
        self.assertIn('Semester GPA: 3.00', out)

    def test_fractional_credits(self):
        out = self.run_cli(1, 2, 'Lecture', 4, 1.5, 'Lab', 3, 0.5, 0)
        self.assertIn('Semester GPA: 3.75', out)

    def test_cumulative_uses_unrounded_points(self):
        out = self.run_cli(*EXAMPLE, 4, 3.5, 32, 0)
        self.assertIn('Cumulative GPA: 3.55', out)
        out = self.run_cli(1, 2, 'A', 4, 1, 'B', 3, 2, 4, 3, 1, 0)
        self.assertIn('Cumulative GPA: 3.25', out)

    def test_minimum_rounded_up(self):
        self.assertIn('Minimum required GPA: 3.34', self.run_cli(5, 2, 1, 3, 3, 0))

    def test_exact_target(self):
        self.assertIn('Minimum required GPA: 4.00', self.run_cli(5, 3.5, 32, 8, 3.6, 0))

    def test_impossible_target(self):
        self.assertIn('Target unreachable', self.run_cli(5, 2.0, 40, 3, 3.5, 0))

    def test_zero_required(self):
        self.assertIn('Minimum required GPA: 0.00', self.run_cli(5, 4, 30, 3, 3, 0))

    def test_invalid_input(self):
        out = self.run_cli('x', 1, 0, -1, 1, ' ', 'Math', -1, 5, 'nan', '3bad', 3, 0, -4, 2, 0)
        self.assertIn('Enter a course name', out)
        self.assertGreaterEqual(out.count('Enter grade points'), 4)
        self.assertIn('Enter positive credit hours', out)
        self.assertIn('Semester GPA: 3.00', out)

    def test_edit_and_recalculate(self):
        out = self.run_cli(1, 1, 'SQL', 2, 2, 2, 1, 'SQL', 4, 2, 3, 0)
        self.assertEqual(out.count('Semester GPA: 4.00'), 2)

    def test_new_semester_clears_previous_entries(self):
        out = self.run_cli(*EXAMPLE, 1, 1, 'Calculus', 3.5, 3, 0)
        self.assertIn('Total credits: 3.00', out)
        self.assertIn('Semester GPA: 3.50', out)

    def test_export_and_overwrite_protection(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'gpa-summary.txt'
            self.run_cli(*EXAMPLE, 6, 0, cwd=tmp)
            self.assertIn('Semester GPA: 3.74', path.read_text())
            self.run_cli(1, 1, 'New', 4, 3, 6, 'n', 0, cwd=tmp)
            self.assertIn('Semester GPA: 3.74', path.read_text())
            self.run_cli(1, 1, 'New', 4, 3, 6, 'y', 0, cwd=tmp)
            self.assertIn('Semester GPA: 4.00', path.read_text())

    def test_no_semester(self):
        self.assertEqual(self.run_cli(2, 3, 4, 6, 0).count('Enter a semester first'), 4)

    def test_early_end_of_input(self):
        self.assertIn('Course name:', self.run_cli(1, 1))


if __name__ == '__main__':
    unittest.main(verbosity=2)
