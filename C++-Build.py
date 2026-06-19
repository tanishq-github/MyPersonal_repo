#!/usr/bin/env python3
"""
compile_cpp.py - Compile (and optionally run) a C++ source file using g++/clang++.

Examples:
    python compile_cpp.py main.cpp
    python compile_cpp.py main.cpp -o myprogram
    python compile_cpp.py main.cpp --run
    python compile_cpp.py main.cpp --std=c++20 -O2 --run
    python compile_cpp.py main.cpp --compiler clang++ --flags -Wextra -pthread
"""

import argparse
import os
import subprocess
import sys


def compile_cpp(source_file, output_file=None, std="c++17", optimization="O0",
                 extra_flags=None, compiler="g++"):
    if not os.path.isfile(source_file):
        print(f"Error: source file '{source_file}' not found.")
        sys.exit(1)

    if output_file is None:
        output_file = os.path.splitext(source_file)[0]
        if os.name == "nt":
            output_file += ".exe"

    cmd = [compiler, source_file, "-o", output_file, f"-std={std}", f"-{optimization}", "-Wall"]
    if extra_flags:
        cmd.extend(extra_flags)

    print("Running:", " ".join(cmd))
    result = subprocess.run(cmd, capture_output=True, text=True)

    if result.returncode != 0:
        print("Compilation failed:\n")
        print(result.stderr)
        sys.exit(result.returncode)

    if result.stderr:  # warnings, even on success
        print(result.stderr)

    print(f"Compiled successfully -> {output_file}")
    return output_file


def main():
    parser = argparse.ArgumentParser(description="Compile a C++ source file with g++ or clang++.")
    parser.add_argument("source", help="Path to the .cpp source file")
    parser.add_argument("-o", "--output", help="Output executable name (default: source name without extension)")
    parser.add_argument("--std", default="c++17", help="C++ standard, e.g. c++11/14/17/20 (default: c++17)")
    parser.add_argument("-O", "--optimization", default="O0", help="Optimization level: O0, O1, O2, O3, Os (default: O0)")
    parser.add_argument("--compiler", default="gcc", help="Compiler to use (default: g++)")
    parser.add_argument("--flags", nargs="*", default=[], help="Additional raw compiler flags, e.g. --flags -lpthread -Wextra")
    parser.add_argument("--run", action="store_true", help="Run the executable after a successful compile")

    args = parser.parse_args()

    exe = compile_cpp(args.source, args.output, args.std, args.optimization, args.flags, args.compiler)

    if args.run:
        run_path = exe if (os.path.isabs(exe) or exe.startswith("./") or os.name == "nt") else f"./{exe}"
        print(f"\nRunning {run_path}:\n" + "-" * 40)
        subprocess.run([run_path])


if __name__ == "__main__":
    main()