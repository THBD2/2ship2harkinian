#!/usr/bin/env python3
"""Build the current 2Ship checkout with the THB RC1 UCRT64 toolchain."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

from ninja_compat import fix_archive_flags, fix_sdl_startup

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT.parent / "build-thb-refactor"
TOOLS = ("gcc", "g++", "windres", "cmake", "ninja", "pkgconf")


def locate_prefix(override):
    """Accept an MSYS2 root or its ucrt64 directory. Prefer explicit paths."""
    if override:
        choices = [Path(override)]
    else:
        choices = []
        for name in ("gcc.exe", "cmake.exe"):
            binary = shutil.which(name)
            if binary and Path(binary).parent.parent.name.lower() == "ucrt64":
                choices.append(Path(binary).parent.parent)
        # A prior RC1 build may be outside the default MSYS2 install path.
        for cache in (BUILD / "CMakeCache.txt", ROOT.parent / "build/CMakeCache.txt"):
            if not cache.is_file():
                continue
            lines = cache.read_text(encoding="utf-8", errors="replace").splitlines()
            if not any(x.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=") and
                       Path(x.split("=", 1)[1]).resolve() == ROOT for x in lines):
                continue
            for line in lines:
                if line.startswith("CMAKE_C_COMPILER:") and "=" in line:
                    compiler = Path(line.split("=", 1)[1])
                    if compiler.parent.parent.name.lower() == "ucrt64":
                        choices.append(compiler.parent.parent)
        choices.append(Path(os.getenv("SystemDrive", "C:") + "/msys64"))
    for path in choices:
        prefix = path if path.name.lower() == "ucrt64" else path / "ucrt64"
        if all((prefix / "bin" / (tool + ".exe")).is_file() for tool in TOOLS):
            return prefix.resolve()
    raise RuntimeError("Missing UCRT64 tools. Set --msys2 to the MSYS2 root with " + ", ".join(TOOLS))


def validate_tree():
    for module in ("ZAPDTR", "OTRExporter", "libultraship"):
        if not (ROOT / module / ".git").exists() and not (ROOT / module / "CMakeLists.txt").is_file():
            raise RuntimeError(f"Missing {module}. Check submodules in this checkout.")
    zapd = (ROOT / "ZAPDTR/ZAPD/CMakeLists.txt").read_text(encoding="utf-8-sig")
    if "--whole-archive" not in zapd or "MINGW" not in zapd:
        raise RuntimeError("Use the MinGW-compatible ZAPDTR checkout (RC1 commit 866e1b8).")
    if BUILD.resolve() != BUILD or BUILD.is_symlink():
        raise RuntimeError(f"Unexpected build directory link: {BUILD}")
    if BUILD.exists() and any(BUILD.iterdir()):
        cache = BUILD / "CMakeCache.txt"
        if not cache.is_file():
            raise RuntimeError(f"Non-empty directory without CMake cache: {BUILD}")
        lines = cache.read_text(encoding="utf-8", errors="replace").splitlines()
        homes = [x.split("=", 1)[1] for x in lines if x.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=")]
        if len(homes) != 1 or Path(homes[0]).resolve() != ROOT:
            raise RuntimeError(f"Build directory belongs to another checkout: {BUILD}")


def build(prefix, jobs):
    validate_tree()
    binary = prefix / "bin"
    cmake = binary / "cmake.exe"
    env = os.environ.copy()
    for key in ("CMAKE_TOOLCHAIN_FILE", "CMAKE_GENERATOR_PLATFORM", "CMAKE_GENERATOR_TOOLSET",
                "PKG_CONFIG_LIBDIR", "VCPKG_ROOT", "CMAKE_PREFIX_PATH", "CC", "CXX"):
        env.pop(key, None)
    env["PATH"] = str(binary) + os.pathsep + env["PATH"]
    env["MSYSTEM"] = "UCRT64"
    env["PKG_CONFIG_PATH"] = os.pathsep.join(str(prefix / p) for p in ("lib/pkgconfig", "share/pkgconfig"))
    flags = {
        "CMAKE_C_COMPILER": binary / "gcc.exe",
        "CMAKE_CXX_COMPILER": binary / "g++.exe",
        "CMAKE_RC_COMPILER": binary / "windres.exe",
        "CMAKE_MAKE_PROGRAM": binary / "ninja.exe",
        "CMAKE_PREFIX_PATH": prefix,
        "Python3_EXECUTABLE": Path(sys.executable),
        "PKG_CONFIG_EXECUTABLE": binary / "pkgconf.exe",
    }

    def run(*args):
        subprocess.run([str(cmake), *map(str, args)], cwd=ROOT, env=env, check=True)

    print(f"UCRT64: {prefix}\nBuild: {BUILD}", flush=True)
    run("-S", ROOT, "-B", BUILD, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_POLICY_VERSION_MINIMUM=3.5", "-DCMAKE_DISABLE_PRECOMPILE_HEADERS=ON",
        "-DBUILD_CROWD_CONTROL=OFF", "-DCMAKE_C_STANDARD=17",
        *(f"-D{k}={v.as_posix()}" for k, v in flags.items()))
    # RC1 dependencies can emit MSVC archive syntax or SDL2main on MinGW.
    # Restrict adjustments to the generated files in this build directory.
    for target in ("Generate2ShipOtr", "2ship"):
        fix_archive_flags(BUILD, print)
        fix_sdl_startup(BUILD, print)
        run("--build", BUILD, "--target", target, "--parallel", jobs)
    out = BUILD / "mm"
    for name in ("2ship.exe", "2ship.o2r"):
        file = out / name
        if not file.is_file() or file.stat().st_size == 0:
            raise RuntimeError(f"Missing output: {file}")
    if (BUILD / "gamecontrollerdb.txt").is_file():
        shutil.copy2(BUILD / "gamecontrollerdb.txt", out)
    print(f"BUILD OK: {out}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--msys2", default=os.getenv("THB_MSYS2"), help="MSYS2 root or ucrt64 prefix")
    parser.add_argument("--jobs", type=int, default=4)
    options = parser.parse_args()
    if options.jobs < 1:
        parser.error("--jobs must be positive")
    try:
        build(locate_prefix(options.msys2), options.jobs)
    except (RuntimeError, OSError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"STOP: {error}\n")
