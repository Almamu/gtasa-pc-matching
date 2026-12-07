# What a pipeline needs to build the Windows exes on Linux (tools/modern.py --link, release.yml's Windows x86 build and
# the pull requests' check), on the nixpkgs devenv.lock pins: keep the two in step. clang, lld (lld-link), LLVM
# (llvm-objcopy) and shaderc (glslc, for the Vulkan renderer's SPIR-V table, tools/vkspirv.py), and wine for deps/'s
# VC7 rc.exe (the resources).
#
#   nix-shell nix/ci-shell.nix --run 'python3 tools/modern.py --link --opt'
{ pkgs ? import (builtins.fetchTarball {
    url = "https://github.com/cachix/devenv-nixpkgs/archive/760b85220489f69855e6df78a6d1dad5873f8bf6.tar.gz";
    sha256 = "sha256-4AdYH2HoD21mys5lk9NoDcM2Z7iPeEUjxJeGE3Pw278=";
  }) { } }:

pkgs.mkShell {
  packages = with pkgs; [
    # rc.exe only has to run, not draw anything
    wineWow64Packages.minimal
    (python3.withPackages (ps: with ps; [ pefile ]))
    unzip
    llvmPackages.clang llvmPackages.lld llvmPackages.llvm shaderc
  ];
}
