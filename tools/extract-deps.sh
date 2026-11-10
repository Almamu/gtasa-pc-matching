#!/usr/bin/env bash
# Unpacks what tools/fetch-deps.sh downloaded, in place, and checks the base executable.
set -euo pipefail
cd "$(dirname "$0")/.."

unar -q -f -p CVehicle -o deps/compact deps/compact/compact.rar
echo "23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419  deps/compact/gta_sa_compact.exe" | sha256sum -c

unzip -q -o deps/rw36/RW36.zip -d deps/rw36

# only the C/C++ toolchain, setup isn't needed
vs="PROGRAM FILES/MICROSOFT VISUAL STUDIO .NET"
7zz x -y -bso0 -bsp0 -odeps/vsnet2002/image deps/vsnet2002/en_vs.net_pro_full.exe \
  "$vs/VC7/BIN/*" "$vs/VC7/INCLUDE/*" "$vs/VC7/LIB/*" "$vs/VC7/PLATFORMSDK/*" "$vs/COMMON7/IDE/MSPDB70.DLL" "$vs/COMMON7/IDE/MSOBJ70.DLL"
7zz e -y -bso0 -bsp0 -odeps/vsnet2002/image/runtime deps/vsnet2002/en_vs.net_pro_full.exe "WIN/SYSTEM/MSVCR70.DLL" "WIN/SYSTEM/MSVCP70.DLL"
bin="deps/vsnet2002/image/$vs/VC7/BIN"
cp -f deps/vsnet2002/image/runtime/*.DLL "deps/vsnet2002/image/$vs/COMMON7/IDE/MSPDB70.DLL" "$bin/"

7zz e -y -bso0 -bsp0 -odeps/vsnet2002/image/msi deps/vsnet2002/en_vs.net_pro_full.exe VS_SETUP.MSI
python tools/extract-psdk.py deps/vsnet2002/image/msi/VS_SETUP.MSI "deps/vsnet2002/image/$vs/VC7/PLATFORMSDK"

# ML can't assemble several files from a path with spaces
mv -f -T "deps/vsnet2002/image/$vs/VC7" deps/vc7

# dx90bsdk.exe wraps dx9bsdk.exe, a self-extracting zip
7zz e -y -bso0 -bsp0 -odeps/dx90bsdk/x deps/dx90bsdk/dx90bsdk.exe
7zz x -y -bso0 -bsp0 -odeps/dx90bsdk/sdk deps/dx90bsdk/x/dx9bsdk.exe "Include/*" "Lib/*"

unzip -q -o deps/qt6sdk/QT6SDK_Win.zip -d deps/qt6sdk

# VC10 is only for tools/dual.py, and isn't downloaded either: it's the VC folder's bin/, include/ and lib/ of Visual
# C++ 2010 Express RTM (https://archive.org/details/vs-2010-express-1, VS2010Express1.iso, sha256
# a9d5dcdf55e539a06547a8ebbc63d55dc167113e09ee9e42096ab9098313039b), with SP1's files over them (the SP1 DVD,
# https://archive.org/details/mu_visual_studio_2010_sp1_x86_dvd_651704, sha256
# fce24f0e3f95fdeb54b806be3266f3b61a1e6b5b78c7e6c13c36fc1a6f5ba0ad), and SP1's msvcr100.dll and msvcp100.dll in bin/.
# docs/steam.md lists what SP1 replaces. The deps zip has it ready
if [ -f deps/vc10/bin/cl.exe ]; then
  echo "e4208d3e6a09087ad673cb061559f6f16259218fe9d88f6617fdf33f28c594fb  deps/vc10/bin/cl.exe" | sha256sum -c
else
  echo "no deps/vc10: dual.py can't compare against the Steam exe, which nothing else needs"
fi

# the IDA database isn't downloaded: extract it to deps/ida-android by hand
if [ -f deps/ida-android/gta_sa_ifarbod_compact.i64 ]; then
  python tools/idb-dump.py deps/ida-android/gta_sa_ifarbod_compact.i64 deps/ida-android
fi

