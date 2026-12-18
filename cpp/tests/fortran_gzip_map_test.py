#!/usr/bin/env python3
"""Exercise standalone Fortran gzip MAP loading and disk-mode rewinds."""
import gzip
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unittest

EXE = Path(sys.argv[1]).resolve()
ROOT = Path(sys.argv[2]).resolve()
sys.argv = sys.argv[:1]

DRIVER = """\
      PROGRAM TESTDISK
      USE VBMAPGZIP
      IMPLICIT DOUBLE PRECISION (A-H,O-Z)
      CHARACTER*256 NAME
      CHARACTER*3 FUNIT(10)
      CHARACTER*64 FSTR,RWFFILE,INTFILE,LOCFILE
      COMMON /FILNAM/ IOUTVB,FSTR,RWFFILE,INTFILE,LOCFILE,LENFIL,FUNIT
      COMMON /LTAB/NTYPE,MAPINCORE,MEL,MSP,LOOKTB(6,100),NGRECD(4,100)
      INTEGER*4 MAP(3,30)
      IOUTVB=6
      IOMAP=20
      N=4
      NSPIN=0
      MSIZE=30
      CALL GETARG(1,NAME)
      CALL MAPOPEN(IOMAP,NAME,IOS)
      IF(IOS.NE.0) STOP 2
      CALL LOADMAP(IOMAP,N,NSPIN,NTYPE,MAPINCORE,MVBM,
     &             LOOKTB,NGRECD,MAP,MSIZE)
      WRITE(*,*) 'MODE',MAPINCORE,NTYPE
      DO ITYPE=1,NTYPE
        CALL MAPADD(IOMAP,MAP,ITYPE,NADSTA,MSIZE)
        WRITE(*,*) ITYPE,NGRECD(3,ITYPE),
     &             ((MAP(J,I),J=1,3),I=1,NGRECD(3,ITYPE))
      END DO
      END
      SUBROUTINE ABRTVB()
      STOP 3
      END
"""


class FortranGzipMapTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="vbfbuild-", dir="/tmp")
        cls.build_dir = Path(cls.build.name)
        source = (ROOT / "SRC" / "vb2000.src").read_text()
        start = source.index("C000  MODULE VBMAPGZIP\n")
        end = source.index("C000  END MODULE VBMAPGZIP\n", start)
        end += len("C000  END MODULE VBMAPGZIP\n")
        module = source[start:end].replace("C000", "    ")
        start = source.index("      SUBROUTINE MAPADD(")
        end = source.index("      SUBROUTINE LAPLACE(", start)
        routines = source[start:end].replace("C000", "    ").replace("CTMAP", "     ")
        (cls.build_dir / "driver.f").write_text(module + DRIVER + routines)
        subprocess.run(
            [os.environ.get("CC", "cc"), "-O2", "-c", str(ROOT / "SRC" / "mapgzip.c"),
             "-o", "mapgzip.o"], cwd=cls.build_dir, check=True,
        )
        subprocess.run(
            [os.environ.get("FC", "gfortran"), "-fdefault-integer-8", "-std=legacy",
             "driver.f", "mapgzip.o", "-lz", "-o", "disk"],
            cwd=cls.build_dir, check=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix="vbfgz-", dir="/tmp")
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.maps = self.root / "MAP"
        self.maps.mkdir()
        for name in ("BASET", "VBOLIB"):
            (self.root / name).symlink_to(ROOT / name, target_is_directory=True)

    def fixture(self, name):
        plain = ROOT / "MAP" / name
        if plain.exists():
            return plain.read_bytes()
        return gzip.decompress((ROOT / "MAP" / (name + ".gz")).read_bytes())

    def run_job(self, job):
        with tempfile.TemporaryDirectory(dir=self.root) as work:
            shutil.copy(ROOT / "TESTINP" / (job + ".inp"), work)
            env = os.environ.copy()
            env["VB2000PATH"] = str(self.root)
            return subprocess.run([str(EXE), job], cwd=work, env=env, text=True,
                                  stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                  timeout=300)

    def energies(self, result):
        self.assertEqual(result.returncode, 0, result.stdout[-3000:])
        self.assertIn("TOTAL CPU TIME", result.stdout)
        self.assertNotIn("PROGRAM STOPPED", result.stdout)
        values = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)",
                            result.stdout)
        self.assertTrue(values, result.stdout[-3000:])
        return [float(value) for value in values]

    def test_plain_precedence_and_concatenated_gzip(self):
        name = "MAP0400t"
        data = self.fixture(name)
        plain = self.maps / name
        plain.write_bytes(data)
        expected = self.energies(self.run_job("example01_h2ovb"))
        gz = self.maps / (name + ".gz")
        gz.write_bytes(b"not gzip")
        self.assertEqual(self.energies(self.run_job("example01_h2ovb")), expected)
        plain.unlink()
        split = len(data) // 2
        gz.write_bytes(gzip.compress(data[:split]) + gzip.compress(data[split:]))
        result = self.run_job("example01_h2ovb")
        self.assertEqual(self.energies(result), expected)
        self.assertIn(name + ".gz", result.stdout)

    def test_larger_map_and_vbscf(self):
        for name, job in (("MAP0800t", "example03_h2o86"),
                          ("MAP0301t", "example18_h3bovb")):
            with self.subTest(job=job):
                data = self.fixture(name)
                plain = self.maps / name
                plain.write_bytes(data)
                expected = self.energies(self.run_job(job))
                plain.unlink()
                (self.maps / (name + ".gz")).write_bytes(gzip.compress(data))
                self.assertEqual(self.energies(self.run_job(job)), expected)

    def test_disk_mode_rewinds_and_buffer_boundary(self):
        name = "MAP0400t"
        data = self.fixture(name)
        plain = self.maps / name
        plain.write_bytes(data)
        cmd = [str(self.build_dir / "disk"), str(plain)]
        expected = subprocess.run(cmd, text=True, capture_output=True)
        self.assertEqual(expected.returncode, 0, expected.stdout + expected.stderr)
        self.assertIn("MAP_IN_CORE FAILED", expected.stdout)
        plain.unlink()
        position = data.index(b"-2")
        padded = data[:position] + b" " * (65535 - position) + data[position:]
        (self.maps / (name + ".gz")).write_bytes(gzip.compress(padded))
        result = subprocess.run(cmd, text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(result.stdout, expected.stdout)

    def test_invalid_gzip_fails(self):
        data = gzip.compress(self.fixture("MAP0400t"))
        corrupt = bytearray(data)
        corrupt[-8] ^= 1
        gz = self.maps / "MAP0400t.gz"
        for invalid in (b"not gzip", data[:-4], bytes(corrupt)):
            with self.subTest(length=len(invalid)):
                gz.write_bytes(invalid)
                result = self.run_job("example01_h2ovb")
                self.assertNotEqual(result.returncode, 0, result.stdout[-3000:])
                self.assertIn("gzip MAP file", result.stdout)


if __name__ == "__main__":
    unittest.main()
