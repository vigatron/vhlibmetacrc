#!/usr/bin/env python3
"""Build and run all unit tests for vhlibmetacrc via CMake + CTest.

The script configures the project, builds it, and runs every registered
test through CTest. It uses only the Python standard library.

Exit code is 0 only when every test passes.
"""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Configure, build and run all vhlibmetacrc tests."
    )
    parser.add_argument(
        "--build-dir",
        default=None,
        help="Build directory (default: <project-root>/build).",
    )
    parser.add_argument(
        "--clean",
        action="store_true",
        help="Remove the build directory before configuring.",
    )
    parser.add_argument(
        "--no-build",
        action="store_true",
        help="Skip configure/build and only run CTest.",
    )
    return parser.parse_args()


def find_tool(name: str) -> str:
    tool = shutil.which(name)
    if tool is None:
        sys.exit(f"error: required tool '{name}' was not found in PATH")
    return tool


def run(cmd: list[str]) -> int:
    print("+ " + " ".join(cmd), flush=True)
    return subprocess.call(cmd)


def main() -> int:
    args = parse_args()

    script_dir = Path(__file__).resolve().parent
    root = script_dir.parent
    build_dir = Path(args.build_dir).resolve() if args.build_dir else root / "build"

    cmake = find_tool("cmake")
    ctest = find_tool("ctest")

    if args.clean and build_dir.exists():
        print(f"Removing build directory: {build_dir}", flush=True)
        shutil.rmtree(build_dir)

    if not args.no_build:
        rc = run([cmake, "-S", str(root), "-B", str(build_dir),
                  "-DBUILD_TESTING=ON"])
        if rc != 0:
            print("error: CMake configuration failed", file=sys.stderr)
            return rc

        rc = run([cmake, "--build", str(build_dir), "-j"])
        if rc != 0:
            print("error: build failed", file=sys.stderr)
            return rc

    rc = run([ctest, "--test-dir", str(build_dir), "--output-on-failure"])
    if rc != 0:
        print("error: one or more tests failed", file=sys.stderr)
        return rc

    print("All tests passed.")
    return 0


if __name__ == "__main__":
    sys.exit(main())