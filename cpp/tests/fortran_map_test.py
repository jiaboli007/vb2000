#!/usr/bin/env python3
"""Test the standalone Fortran MAP allocator with small synthetic files."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
DRIVER = """\
      PROGRAM TESTMAP
      USE VBMAPSTORE
      IMPLICIT NONE
      CHARACTER*256 FILENAME
      CALL GETARG(1,FILENAME)
      OPEN(UNIT=20,FILE=FILENAME,STATUS='OLD',FORM='FORMATTED')
      CALL ALLOCMAP(20,6)
      WRITE(*,*) MM,SIZE(MAP,1),SIZE(MAP,2)
      CALL ALLOCMAP(20,6)
      WRITE(*,*) MM,SIZE(MAP,1),SIZE(MAP,2)
      CLOSE(20)
      END
"""
END = "0 0 0 0 0 0 0 0 0 0\n"


class FortranMapTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.work = Path(cls.temp.name)
        source = (ROOT / "SRC" / "vb2000.src").read_text()
        start = source.index("C000  MODULE VBMAPGZIP\n")
        end = source.index("C000  END MODULE VBMAPGZIP\n", start)
        end += len("C000  END MODULE VBMAPGZIP\n")
        gzip_module = source[start:end].replace("C000", "    ")
        start = source.index("CDMP  MODULE VBMAPSTORE\n")
        end = source.index("CDMP  END MODULE VBMAPSTORE\n", start)
        end += len("CDMP  END MODULE VBMAPSTORE\n")
        module = source[start:end].replace("CDMP", "    ")
        (cls.work / "module.f").write_text(gzip_module + module)
        (cls.work / "driver.f").write_text(DRIVER)
        subprocess.run(
            [os.environ.get("CC", "cc"), "-O2", "-c",
             str(ROOT / "SRC" / "mapgzip.c"), "-o", "mapgzip.o"],
            cwd=cls.work, check=True, capture_output=True, text=True,
        )
        subprocess.run(
            [os.environ.get("FC", "gfortran"), "-fdefault-integer-8",
             "-std=legacy", "module.f", "driver.f", "mapgzip.o", "-lz",
             "-o", "testmap"],
            cwd=cls.work, check=True, capture_output=True, text=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.temp.cleanup()

    def run_map(self, contents):
        path = self.work / "map.txt"
        path.write_text(contents)
        return subprocess.run(
            [str(self.work / "testmap"), str(path)],
            text=True, capture_output=True,
        )

    def test_allocates_total_and_reallocates(self):
        data = ("20 0 1 0\n"
                "1 0 2 0 0 0 0 0 0 0\n1 2 3\n"
                "1 0 3 0 0 0 0 0 0 0\n4 5 6\n" + END)
        result = self.run_map(data)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(result.stdout.split(), ["5", "3", "5"] * 2)

    def test_rejects_truncated_file(self):
        result = self.run_map("20 0 1 0\n1 0 2 0 0 0 0 0 0 0\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("INVALID OR UNREADABLE MAP FILE", result.stdout)

    def test_allocates_type_larger_than_old_limit(self):
        data = "20 0 1 0\n1 0 120878868 0 0 0 0 0 0 0\n0\n" + END
        result = self.run_map(data)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(result.stdout.split(), ["120878868", "3", "120878868"] * 2)

    def test_rejects_record_count_above_limit(self):
        result = self.run_map("20 0 1 0\n1 0 3250000001 0 0 0 0 0 0 0\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("MAP FILE EXCEEDS 3250000000 RECORDS", result.stdout)


if __name__ == "__main__":
    unittest.main()
