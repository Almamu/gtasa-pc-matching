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
# the Windows Media Format 9 Series SDK, for wmsdkidl.h's GUIDs and wmsdk.h's strings (the game's osw/video code
# includes them with initguid.h): Microsoft's own download, kept by the Wayback Machine
fetch wmfsdk9 WMFormatSDK.exe https://web.archive.org/web/20060106061547id_/http://download.microsoft.com/download/0/9/6/096c0a87-9edc-40a5-9ebc-ee8e3605ddb2/WMFormatSDK.exe \
  50b703ab27f03fc9e909f3ff9707cf6a81d7054bb0a761324b4b5df0b97131d5
# the Ogg Vorbis SDK of Nov 2003 (vorbisfile.h and vorbisfile.lib), vorbis.com's own download, kept by the Wayback Machine
fetch oggvorbis-win32sdk-1.0.1 OggVorbis-win32sdk-1.0.1.zip https://web.archive.org/web/20160420051043id_/http://www.vorbis.com/files/1.0.1/windows/OggVorbis-win32sdk-1.0.1.zip \
  fead50bbdf6a17e695b8b628f4ebe2c64a8f589ca6b983909484f4f361afbfcc
# Creative's EAX 4.0 eax.h (rev 1.6.3, Feb 2003), as Jedi Academy's released source has it: Creative's SDK isn't online
fetch eax40/include eax.h https://raw.githubusercontent.com/grayj/Jedi-Academy/master/codemp/client/eax/eax.h \
  10b2b2c4532185009280e64200c892e470dfe59fba2be3d74a6074709eb55b97
# Creative's EAX Unified import library (EAX.DLL by ordinal, EAXDirectSoundCreate8 at 6), as the EAX 2.0 SDK in Dark
# Basic Pro's released source has it: Creative's EAX 4.0 Unified SDK download is login-only and not archived
fetch eax-unified/lib eax.lib https://raw.githubusercontent.com/Dark-Basic-Software-Limited/Dark-Basic-Pro/Initial-Files/SDK/EAX2/Libs/eax.lib \
  0c18782e18790cef8ff1b74226248211ab9eba95744b56e30eb0d54ad1522fa8
# zlib, libpng and libjpeg aren't downloaded: their releases' files are committed in thirdparty/ (docs/third-party.md)
