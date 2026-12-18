#!/usr/bin/env python3
"""Exercise plain and compressed MAP files in both in-core and disk modes."""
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


class GzipMapTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix="vbgz-", dir="/tmp")
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.maps = self.root / "MAP"
        self.maps.mkdir()
        for name in ("BASET", "VBOLIB"):
            (self.root / name).symlink_to(ROOT / name, target_is_directory=True)

    def run_job(self, job, map_limit=None):
        with tempfile.TemporaryDirectory(dir=self.root) as work:
            shutil.copy(ROOT / "TESTINP" / (job + ".inp"), work)
            env = os.environ.copy()
            env["VB2000PATH"] = str(self.root)
            env.pop("VB2000_MAP_LIMIT", None)
            if map_limit is not None:
                env["VB2000_MAP_LIMIT"] = str(map_limit)
            return subprocess.run(
                [str(EXE), job], cwd=work, env=env, text=True,
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300,
            )

    def fixture(self, name):
        plain = ROOT / "MAP" / name
        if plain.exists():
            return plain.read_bytes()
        return gzip.decompress((ROOT / "MAP" / (name + ".gz")).read_bytes())

    def assert_completed(self, result):
        self.assertEqual(result.returncode, 0, result.stdout[-3000:])
        self.assertIn("TOTAL CPU TIME", result.stdout)
        self.assertNotIn("PROGRAM STOPPED", result.stdout)
        energies = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)",
                              result.stdout)
        self.assertTrue(energies, result.stdout[-3000:])
        return [float(e) for e in energies]

    def test_compressed_matches_plain_and_plain_takes_precedence(self):
        name = "MAP0400t"
        plain = self.maps / name
        data = self.fixture(name)
        plain.write_bytes(data)
        job = "example01_h2ovb"
        expected = self.assert_completed(self.run_job(job))
        compressed = self.maps / (name + ".gz")
        compressed.write_bytes(b"not gzip")
        self.assertEqual(self.assert_completed(self.run_job(job)), expected)
        plain.unlink()
        split = len(data) // 2
        compressed.write_bytes(gzip.compress(data[:split]) + gzip.compress(data[split:]))
        result = self.run_job(job)
        self.assertEqual(self.assert_completed(result), expected)
        paths = re.findall(r"MAP FILE IS:\s*(\S+)", result.stdout)
        self.assertTrue(paths)
        self.assertTrue(all(path.endswith(name + ".gz") for path in paths), paths)

    def test_compressed_disk_mode_matches_plain(self):
        name = "MAP0400t"
        plain = self.maps / name
        data = self.fixture(name)
        plain.write_bytes(data)
        job = "example01_h2ovb"
        baseline = self.run_job(job, 30)
        expected = self.assert_completed(baseline)
        self.assertIn("MAP_IN_CORE FAILED", baseline.stdout)
        plain.unlink()
        (self.maps / (name + ".gz")).write_bytes(gzip.compress(data))
        result = self.run_job(job, 30)
        self.assertEqual(self.assert_completed(result), expected)
        self.assertIn("MAP_IN_CORE FAILED", result.stdout)

    def test_integer_crossing_decompression_buffer_boundary(self):
        name = "MAP0400t"
        plain = self.maps / name
        data = self.fixture(name)
        plain.write_bytes(data)
        expected = self.assert_completed(self.run_job("example01_h2ovb"))
        plain.unlink()
        position = data.index(b"-2")
        padded = data[:position] + b" " * (65535 - position) + data[position:]
        (self.maps / (name + ".gz")).write_bytes(gzip.compress(padded))
        self.assertEqual(self.assert_completed(self.run_job("example01_h2ovb")), expected)

    def test_compressed_multibuffer_map_matches_plain(self):
        name = "MAP0800t"
        plain = self.maps / name
        data = self.fixture(name)
        plain.write_bytes(data)
        expected = self.assert_completed(self.run_job("example03_h2o86"))
        plain.unlink()
        (self.maps / (name + ".gz")).write_bytes(gzip.compress(data))
        result = self.run_job("example03_h2o86")
        self.assertEqual(self.assert_completed(result), expected)
        paths = re.findall(r"MAP FILE IS:\s*(\S+)", result.stdout)
        self.assertGreater(len(paths), 1)
        self.assertTrue(all(path.endswith(name + ".gz") for path in paths), paths)

    def test_vbscf_compressed_matches_plain(self):
        name = "MAP0301t"
        plain = self.maps / name
        data = self.fixture(name)
        plain.write_bytes(data)
        expected = self.assert_completed(self.run_job("example18_h3bovb"))
        plain.unlink()
        (self.maps / (name + ".gz")).write_bytes(gzip.compress(data))
        self.assertEqual(self.assert_completed(self.run_job("example18_h3bovb")), expected)

    def test_corrupt_or_truncated_gzip_fails(self):
        name = "MAP0400t"
        compressed = self.maps / (name + ".gz")
        data = gzip.compress(self.fixture(name))
        corrupt = bytearray(data)
        corrupt[-8] ^= 1
        for invalid in (b"not gzip", data[:-4], bytes(corrupt)):
            with self.subTest(length=len(invalid)):
                compressed.write_bytes(invalid)
                result = self.run_job("example01_h2ovb")
                self.assertNotEqual(result.returncode, 0, result.stdout[-3000:])
                self.assertIn("gzip MAP file", result.stdout)


if __name__ == "__main__":
    unittest.main()
