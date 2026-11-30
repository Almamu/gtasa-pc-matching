#!/bin/bash
# The renderer's start in gtasa-pc.app with no game files (docs/macos-port.md#ci): $GTASA_PORT_RENDER_CHECK makes the
# game's window with its GL ES 2.0 context on ANGLE, as the renderer does, prints GL's vendor, renderer and version,
# clears and shows one frame, and exits with 0 if that worked. Run in a scratch HOME and folder, limited to 60 s, with
# SDL's and ANGLE's trace on. GTASA_START_ARCH=x86_64 starts that slice of a universal .app (Rosetta);
# GTASA_START_ENV adds NAME=VALUE settings (DYLD_PRINT_LIBRARIES=1 to see what loads).
#
# usage: render-check.sh APP
# (no set -u: macOS's /bin/bash 3.2 takes an empty "${launcher[@]}" for an unset variable)
app=$1
executable="$app/Contents/MacOS/gtasa-pc"
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
mkdir -p "$scratch/home" "$scratch/start"
launcher=()
if [ -n "${GTASA_START_ARCH:-}" ]; then
  launcher=(arch "-$GTASA_START_ARCH")
fi
(cd "$scratch/start" && env -i HOME="$scratch/home" PATH=/usr/bin:/bin GTASA_PORT_RENDER_CHECK=1 GTASA_PORT_TRACE=1 \
   $GTASA_START_ENV /usr/bin/perl -e 'alarm 60; exec @ARGV or die' "${launcher[@]}" "$executable") \
  > "$scratch/out" 2>&1
status=$?
cat "$scratch/out"
echo "--- render check: exit status $status"
if [ "$status" = 142 ]; then
  echo "::error::render check: still running after 60 s"
  exit 1
elif [ "$status" != 0 ]; then
  echo "::error::render check: exit status $status"
  exit 1
fi
grep "render check: GL renderer" "$scratch/out" | sed 's/^/::notice::/'
exit 0
