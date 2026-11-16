#!/usr/bin/env bash
# Downloads the files the build needs into deps/<name>/ (gitignored) and checks them against their sha256s.
# Files already downloaded are checked and not fetched again; interrupted downloads resume.
set -euo pipefail
cd "$(dirname "$0")/.."

# fetch <name> <file> <url> [sha256]
fetch() {
  local dir="deps/$1" file="$2" url="$3" sha="${4:-}"
  mkdir -p "$dir"
  if [ ! -f "$dir/$file" ] || { [ -n "$sha" ] && ! echo "$sha  $dir/$file" | sha256sum -c --status; }; then
    echo "fetching $file"
    curl -fL --retry 5 --retry-all-errors -C - -o "$dir/$file" "$url"
  fi
  [ -z "$sha" ] || echo "$sha  $dir/$file" | sha256sum -c
}

# compact.rar is password protected, tools/extract-deps.sh unpacks it
fetch compact compact.rar https://public.sannybuilder.com/gtasa_exe_idb/compact.rar \
  576afc9d4b25a988490fc671e00def3575c6b358b2113b4e1420fe743c72a3fe
fetch vsnet2002 en_vs.net_pro_full.exe https://archive.org/download/en_vs.net_pro_full/en_vs.net_pro_full.exe \
  440949f3d152ee0375050c2961fc3c94786780b5aae7f6a861a5837e03bf2dac
fetch dx90bsdk dx90bsdk.exe https://archive.org/download/dx90bsdk/dx90bsdk.exe \
  8949747e609c4d8422772ad4334d86199e69411e1fbd2ae043cf8783e8f2c31b
fetch qt6sdk QT6SDK_Win.zip https://ftpmirror.your.org/pub/misc/apple/ftp.apple.com/developer/Development_Kits/QT6SDK_Win.zip \
  b5a921394d642c7b3228ac755ffb63d8497751beed24286af8387aae4fda67ff
fetch rw36 RW36.zip http://aap.papnet.eu/RW/RW36.zip \
  fad9555d05e4aa4e97ca51a0ce077563868b6c837ee1a387a6626e65c85ee64c
# RenderWare's compiler, VC6 SP5 with the Processor Pack: the Visual C++ 6.0 disc only for MSPDB60.DLL, SP5 for the
# compiler and the Processor Pack for its C2.DLL
fetch vc6 VCP600ENU1.7z https://archive.org/download/X04-58170/1999-02_X04-58170_X04-58170_VCP600ENU1.7z \
  4e3fa95110e263fe4a42fe151b3f5208d414db72c006beee999a76c6c0ed4261
fetch vc6 vs6sp5.exe https://archive.org/download/vcpp5/vs6sp5.exe \
  10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604
fetch vc6 vcpp5.exe https://archive.org/download/vcpp5/vcpp5.exe \
  96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c
# zlib's and libpng's original releases, compiled by tools/libsource.py. libpng's md5 is SourceForge's own
fetch zlib-1.1.3 zlib-1.1.3.tar.gz https://zlib.net/fossils/zlib-1.1.3.tar.gz \
  cae5847bc0e1cf113d3f70d037400da3e47c2e2b7b1c96b0b08447a5fbb906f4
fetch libpng-1.0.12 libpng-1.0.12.tar.gz \
  https://downloads.sourceforge.net/project/libpng/libpng10/older-releases/1.0.12/libpng-1.0.12.tar.gz \
  e2ba46d58e7a1a7034d01a27da8ac1d189ae3fb233dbf06f0cf00e4d5d33645f
# libjpeg 6b, which the game has among its own objects: IJG's own release. tools/libsource.py reads its sources out of
# the archive and compiles them, nothing is unpacked (gtasa-android's thirdparty/jpeg-6b is these files with its
# patches applied)
fetch jpeg-6b jpegsrc.v6b.tar.gz https://www.ijg.org/files/jpegsrc.v6b.tar.gz \
  75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d
