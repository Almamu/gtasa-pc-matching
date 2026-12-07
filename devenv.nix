{ pkgs, ... }:

{
  packages = with pkgs; [
    # VC7's rc.exe (the Windows exes' resources) is a 32-bit Windows program, and the Windows exes are played under
    # wine (tools/playtest.py): the game needs graphics, and GStreamer for its movies, which only the full package has
    wineWow64Packages.stableFull

    # playtesting on a display of its own, without taking over the desktop
    xorg-server
    openbox
    xdotool
    imagemagick

    # archive / file inspection
    unzip
    unar # compact.rar
    msitools # the Platform SDK is embedded in VS_SETUP.MSI
    _7zz
    file
    binutils

    # PE + PDB tooling (llvm-objdump, llvm-readobj, llvm-pdbutil...)
    llvmPackages.llvm
    # lld-link, for modern.py --link: the Windows exes (#4684)
    llvmPackages.lld
    # and the GL ES and Khronos headers (GLES2/gl2.h, EGL/egl.h, KHR/khrplatform.h) its OpenGL renderer is built
    # against (tools/modernrender.py, #4688): libglvnd's, approved for the Linux port (2026-11-30)
    libglvnd.dev
    # its Vulkan renderer's headers and the host's glslc, which compiles the renderer's SPIR-V at build time
    # (tools/vkspirv.py, #4724): the Vulkan headers and shaderc approved for the Linux port (2026-12-01, #4683)
    vulkan-headers
    shaderc

    # disassembly / decompilation
    ghidra
  ];

  # pefile for PE parsing (tools/playtest.py)
  languages.python = {
    enable = true;
    package = pkgs.python3.withPackages (ps: with ps; [ pefile ]);
  };

  # readelf output is localized otherwise, which breaks grepping
  env.LC_ALL = "C";
}
