# The Linux port's build (port/linux, docs/linux-port.md): an i686 environment, so the compiler, glibc and the
# libraries are all 32-bit and pkg-config finds them. On the nixpkgs devenv.lock pins, as nix/ci-shell.nix; apart from
# devenv.nix, which the matching build uses and which this leaves as it is. The dependencies are the ones the user
# approved for the port (2026-11-30), as system packages, none copied into the tree.
#
#   nix-shell nix/linux-port-shell.nix --run 'cmake -S port/linux -B build/linux && cmake --build build/linux'
#
# Elsewhere, the same packages by their distribution's names are in docs/linux-port.md#dependencies.
#
# --arg withXvfb true adds a virtual X display and the X tools port/linux/tools/xvfb-check.py runs the SDL2 build with
# (Xvfb, xdotool, xwininfo, xprop): for testing only, the game doesn't use them.
#
# --arg x64 true is the x86-64 build instead (#4659, the macOS port's first step: docs/linux-port.md#x86-64): the same
# packages in their 64-bit builds, and CMake configured with -DGTASA_PORT_ARCH=x86_64 in a build folder of its own
#   nix-shell nix/linux-port-shell.nix --arg x64 true --run 'cmake -S port/linux -B build/linux64 -DGTASA_PORT_ARCH=x86_64 && cmake --build build/linux64'
{ pkgs ? import (builtins.fetchTarball {
    url = "https://github.com/cachix/devenv-nixpkgs/archive/760b85220489f69855e6df78a6d1dad5873f8bf6.tar.gz";
    sha256 = "sha256-4AdYH2HoD21mys5lk9NoDcM2Z7iPeEUjxJeGE3Pw278=";
  }) { }, withXvfb ? false, x64 ? false }:

let
  # the target's package set: i686 (the default), or the build machine's own x86-64 one
  target = if x64 then pkgs else pkgs.pkgsi686Linux;
in
# clang, as the port's compiler (gcc refuses TaskSeekEntity.h's templates: docs/linux-port.md)
target.mkShell.override { stdenv = target.clangStdenv; } {
  # the tools run on the build machine
  nativeBuildInputs = with pkgs; [ cmake pkg-config python3 ]
    ++ pkgs.lib.optionals withXvfb [ pkgs.xorg-server pkgs.xdotool pkgs.xwininfo pkgs.xprop ];
  # the target's (i686 or x86-64) libraries: the window and input, GLES 2.0 through EGL (phase 2), OpenAL (phase 3), Vorbis for PC's streams,
  # FFmpeg for the movies (phase 5)
  buildInputs = with target; [ SDL2 libGL libglvnd mesa openal libogg libvorbis ffmpeg ];
}
