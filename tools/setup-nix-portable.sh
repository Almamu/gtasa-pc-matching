#!/usr/bin/env bash
set -euo pipefail

version=v012
sha256=b409c55904c909ac3aeda3fb1253319f86a89ddd1ba31a5dec33d4a06414c72a
git_version=2.56.0
git_sha256=aa81cc80b721cf288eecd74032b34433a00fd3702c9731e19f2896d49db818b4
tool_dir="$RUNNER_TEMP/nix-portable-bin"
tool="$tool_dir/nix-portable"
git_dir="$RUNNER_TEMP/static-git-$git_version"
git_archive="$RUNNER_TEMP/static-git-$git_version.tar.gz"
portable_home="$RUNNER_TEMP/nix-portable-home"
portable_store="$RUNNER_TOOL_CACHE/nix-portable-$version"

download_cache="$RUNNER_TOOL_CACHE/downloads"

mkdir -p "$tool_dir" "$git_dir" "$portable_home" "$portable_store" "$download_cache"

# fetch URL SHA256 DEST: a copy kept in the runner's tool cache is used when its hash checks, so that
# GitHub's release downloads being down doesn't stop a run
fetch() {
  local cached="$download_cache/$2"
  if ! echo "$2  $cached" | sha256sum --check --status 2>/dev/null; then
    curl -fsSL --retry 8 --retry-all-errors --retry-max-time 300 "$1" -o "$cached.$$" || {
      echo "::error::couldn't download $1, and the runner has no copy of it"
      exit 1
    }
    echo "$2  $cached.$$" | sha256sum --check --status || {
      echo "::error::the download of $1 failed its SHA-256 check"
      rm -f "$cached.$$"
      exit 1
    }
    mv "$cached.$$" "$cached"
  fi
  cp "$cached" "$3"
}
fetch "https://github.com/DavHau/nix-portable/releases/download/$version/nix-portable-x86_64" "$sha256" "$tool"
chmod +x "$tool"
fetch "https://github.com/darkvertex/static-git/releases/download/$git_version/git-binaries.linux-64bit.tar.gz" "$git_sha256" "$git_archive"
tar -xzf "$git_archive" -C "$git_dir" git
chmod +x "$git_dir/git"
rm "$git_archive"
ln -sf "$tool" "$tool_dir/nix-shell"
echo "$tool_dir" >> "$GITHUB_PATH"
echo "NP_LOCATION=$portable_store" >> "$GITHUB_ENV"
echo "NP_GIT=$git_dir/git" >> "$GITHUB_ENV"
echo "HOME=$portable_home" >> "$GITHUB_ENV"
