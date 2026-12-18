#!/usr/bin/env python3
"""Exercise build-script platform selection without requiring cross-compilers."""
import os
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]

UNAME = """#!/bin/sh
case "$1" in
    -s) echo "$TEST_SYSTEM" ;;
    -m) echo "$TEST_MACHINE" ;;
    *) exit 1 ;;
esac
"""

COMPILER = """#!/bin/sh
echo "$0 $*" >> "$TEST_LOG"
compile=0
output=
input=
previous=
for arg in "$@"; do
    if [ "$previous" = -o ]; then output=$arg; fi
    case "$arg" in
        -c) compile=1 ;;
        *.f|*.c) input=$arg ;;
    esac
    previous=$arg
done
if [ "$compile" = 0 ] && [ "${FAIL_LINK:-0}" = 1 ]; then exit 1; fi
if [ "$input" = vb2000.f ]; then cp "$input" "$TEST_SOURCE"; fi
if [ -z "$output" ]; then
    output=$(basename "$input")
    output="${output%.*}.o"
fi
: > "$output"
"""


class BuildScriptsTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.work = Path(self.tmp.name)
        self.bin = self.work / "bin"
        self.bin.mkdir()
        for name, contents in (("uname", UNAME), ("fc", COMPILER), ("cc", COMPILER)):
            path = self.bin / name
            path.write_text(contents)
            path.chmod(0o755)
        self.env = os.environ.copy()
        self.env.update(
            PATH=str(self.bin) + os.pathsep + os.defpath,
            FC=str(self.bin / "fc"),
            CC=str(self.bin / "cc"),
            VB2000_SRC_DIR=str(ROOT / "SRC"),
            TEST_LOG=str(self.work / "commands"),
            TEST_SOURCE=str(self.work / "processed.txt"),
        )
        for name in ("EXTRA_FFLAGS", "VB2000_KEEP_INCLUDES", "FAIL_LINK"):
            self.env.pop(name, None)

    def install(self, system, machine, answer="1\n"):
        self.env.update(TEST_SYSTEM=system, TEST_MACHINE=machine)
        return subprocess.run(
            ["csh", "-f", str(ROOT / "install")], cwd=self.work,
            env=self.env, input=answer, text=True, capture_output=True,
        )

    def test_platform_flags_and_dynamic_map(self):
        (self.work / "other.f").write_text("keep")
        (self.work / "vb2other.o").write_text("keep")
        cases = [
            ("Linux", "x86_64", "1\ny\ny\n", True),
            ("Linux", "aarch64", "1\ny\ny\n", False),
            ("Darwin", "arm64", "1\ny\ny\n", False),
            ("Darwin", "x86_64", "9\n7\ny\ny\n", False),
        ]
        for system, machine, answer, large_map in cases:
            with self.subTest(system=system, machine=machine):
                result = self.install(system, machine, answer)
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                source = (self.work / "processed.txt").read_text()
                dynamic = len(re.findall(r"^      COMMON /MAPINFO/", source, re.MULTILINE))
                static = len(re.findall(r"^      COMMON /MAP/MAP", source, re.MULTILINE))
                self.assertEqual((dynamic, static), (0, 4) if large_map else (4, 0))
                if large_map:
                    self.assertEqual(len(re.findall(
                        r"^      PARAMETER \(MM=3250000000\)$",
                        source, re.MULTILINE)), 5)
                    between = source.split("      END MODULE VBMAPGZIP\n", 1)[1]
                    between = between.split("      PROGRAM VB2000\n", 1)[0]
                    self.assertIsNone(re.search(r"^      \S", between, re.MULTILINE))
                commands = (self.work / "commands").read_text().splitlines()[-6:]
                fortran = [line for line in commands if line.startswith(str(self.bin / "fc"))]
                self.assertEqual(len(fortran), 4)
                self.assertTrue(all(("-mcmodel=medium" in line) == large_map
                                    for line in fortran))
                self.assertTrue(all("-fdefault-integer-8" in line for line in fortran[:3]))
                c_commands = [line for line in commands
                              if line.startswith(str(self.bin / "cc"))]
                self.assertEqual(len(c_commands), 2)
                self.assertTrue(all(("-m64" in line) == large_map
                                    for line in c_commands))
                self.assertIn("-lz", fortran[-1])
                self.assertEqual((self.work / "other.f").read_text(), "keep")
                self.assertEqual((self.work / "vb2other.o").read_text(), "keep")

    def test_link_failure_is_reported(self):
        self.env["FAIL_LINK"] = "1"
        result = self.install("Linux", "x86_64")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Linking failed", result.stdout)
        self.assertNotIn("Installation is completed", result.stdout)

    def test_reference_builder_uses_installer_flags(self):
        build = self.work / "reference"
        self.env.update(TEST_SYSTEM="Linux", TEST_MACHINE="x86_64",
                        VB2000_REFERENCE_BUILD_DIR=str(build),
                        EXTRA_FFLAGS="-fcheck=bounds")
        result = subprocess.run(
            [str(ROOT / "cpp" / "tools" / "build_reference.sh")],
            env=self.env, text=True, capture_output=True,
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertTrue((build / "vb2000_ref.exe").exists())
        commands = (self.work / "commands").read_text().splitlines()
        fortran = [line for line in commands if line.startswith(str(self.bin / "fc"))]
        self.assertEqual(len(fortran), 4)
        self.assertTrue(all("-mcmodel=medium" in line for line in fortran))
        self.assertTrue(all("-fcheck=bounds" in line for line in fortran[:3]))

    def test_stale_cmake_cache_is_preserved(self):
        build = self.work / "build"
        build.mkdir()
        cache = build / "CMakeCache.txt"
        cache.write_text("CMAKE_HOME_DIRECTORY:INTERNAL=/some/other/source\n")
        sentinel = build / "user-file"
        sentinel.write_text("keep")
        self.env["VB2000_BUILD_DIR"] = str(build)
        result = subprocess.run(
            [str(ROOT / "cpp" / "build.sh")], env=self.env,
            text=True, capture_output=True,
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Stale CMake cache", result.stderr)
        self.assertEqual(sentinel.read_text(), "keep")
        self.assertTrue(cache.exists())


if __name__ == "__main__":
    unittest.main()
