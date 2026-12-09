#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Builds the Linux binary release into dist/:
#
#   RA2-linux-x64.tar.gz     ra2yr-native with ra2-engine.so and yr-engine.so (both games in one program), a .desktop
#                            file and an icon, README.txt and licenses/ (Linux x86_64, glibc 2.43+)
#   SHA256SUMS-linux.txt     the SHA-256 of the tarball
#
#   packaging/make_release_linux.sh [--no-build] [--allow-dirty] [--game-exe <game.exe>] [--yr-exe <gamemd.exe>]
#
# A separate script from make_release.sh because that one packages the Mac, Windows and iOS artifacts and therefore
# runs on a Mac with ditto/otool/codesign, while this one builds and packages on Linux. Everything else it shares:
# packaging/notices.sh writes the same licence and source notices, and the game-data refusals are the same
# (tools/check_tree.py's extension and name lists; --game-exe/--yr-exe scan the shipped binaries for any sampled
# 64-byte piece of the player's own executables' code or resources).
#
# One program, as on the Mac and Windows: ra2yr-native, the thin host, loading ra2-engine.so or yr-engine.so from its
# own folder. The Linux launcher is wormeyman's (yr/combined/one_game.cpp, lane L8): each start copies the engine into
# an anonymous memory file (memfd_create) and dlopens /proc/self/fd/<n>, because glibc, like dyld, maps a file once per
# process, and an ended engine's handlers run through its DT_FINI_ARRAY. Yuri's Revenge still needs Red Alert 2's
# files in the same folder (docs/PLAYING.md, "Yuri's Revenge on Linux"), and the one binary is given that one path.
#
# The tarball does not bundle SDL3 or libc++: the binary is linked against the distribution's, and the glibc it needs
# is asserted below so the README's stated requirement cannot drift from the artifact.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"

build=1 allow_dirty=0 game_exe="" yr_exe=""
while [[ $# -gt 0 ]]; do
  case "$1" in
    --no-build) build=0; shift ;;
    --allow-dirty) allow_dirty=1; shift ;;
    --game-exe) game_exe=$2; shift 2 ;;
    --yr-exe) yr_exe=$2; shift 2 ;;
    *) sed -n '3,24p' "$0" | sed 's/^# \{0,1\}//' >&2; exit 64 ;;
  esac
done

say() { printf '%s\n' "$*" >&2; }
die() { printf 'make_release_linux: %s\n' "$*" >&2; exit 1; }
[[ "$(uname -s)" == Linux ]] || die "the Linux release is built on Linux"

# The glibc the artifact requires, as the README states it. The check below fails if either binary needs anything
# newer, because a reader installing on the stated version would otherwise get a loader error instead of a game.
# 2.43, not 2.42: ra2-native needs 2.42 (pthread_gettid_np) but yr-native needs 2.43, for sqrtf -- the game's units
# are compiled with -frounding-math, which stops clang inlining sqrtf into sqrtss, and glibc 2.43 added a new
# versioned sqrtf. Red Alert 2's own tree never calls it, which is why only the Yuri's Revenge binary is affected.
# Binding to the older sqrtf@GLIBC_2.2.5 would drop it back to 2.42; that is a link change for a later cycle, not
# something to slip into a packaging script.
glibc_required="${RA2_LINUX_GLIBC:-2.43}"

if [[ -n "$(git status --porcelain --untracked-files=no)" ]]; then
  [[ $allow_dirty == 1 ]] || die "the working tree has uncommitted changes: commit them first (or --allow-dirty for a trial)"
  say "WARNING: uncommitted changes; SOURCE.txt says so and this is not a release build"
fi
for exe in "$game_exe" "$yr_exe"; do
  [[ -z "$exe" || -f "$exe" ]] || die "no file at $exe"
done

rb="${RA2_RELEASE_BUILD:-build/release}"
# One configure for the artifact: YR + COMBINED produces ra2yr-native and both engines, and build.sh has no Linux
# target that does (README "Building on Linux" gives the same command by hand).
if [[ $build == 1 ]]; then
  export RA2_LLVM_MINGW="${RA2_LLVM_MINGW:-$root/toolchains/llvm-mingw-20261020-ucrt-ubuntu-22.04-x86_64}"
  cc=$(for c in clang clang-21 clang-20 clang-19; do command -v "$c" >/dev/null && { echo "$c"; break; }; done)
  cxx=$(for c in clang++ clang++-21 clang++-20 clang++-19; do command -v "$c" >/dev/null && { echo "$c"; break; }; done)
  [[ -n "$cc" && -n "$cxx" ]] || die "no clang found (sudo apt install clang libc++-dev lld)"
  cmake -S . -B "$rb/linux-one" -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON \
        -DCMAKE_C_COMPILER="$cc" -DCMAKE_CXX_COMPILER="$cxx" -DCMAKE_ASM_COMPILER="$cc" \
        -DCMAKE_CXX_FLAGS="-stdlib=libc++" -DCMAKE_EXE_LINKER_FLAGS="-stdlib=libc++ -fuse-ld=lld"
  cmake --build "$rb/linux-one" --target ra2yr-native ra2-engine yr-engine
fi
host_bin="$rb/linux-one/ra2yr-native"
engines=("$rb/linux-one/ra2-engine.so" "$rb/linux-one/yr-engine.so")
[[ -x "$host_bin" ]] || die "$host_bin is missing: build it (without --no-build)"
for e in "${engines[@]}"; do [[ -f "$e" ]] || die "$e is missing: build it (without --no-build)"; done

dist="$root/dist"
stage=$(mktemp -d "${TMPDIR:-/tmp}/ra2-release-linux.XXXXXX")
trap 'rm -rf "$stage"' EXIT
mkdir -p "$dist"

# ---- game data: refused in the artifact, as the other artifacts do ---------------------------------------------
read -r -a game_ext < <(python3 -I -c "
import ast, sys
src = open(sys.argv[1]).read()
for n in ast.parse(src).body:
    if isinstance(n, ast.Assign) and n.targets[0].id in ('GAME_EXTENSIONS', 'GAME_NAMES'):
        print(' '.join(sorted(ast.literal_eval(n.value))), end=' ')
print()
" tools/check_tree.py)
[[ ${#game_ext[@]} -gt 20 ]] || die "could not read the game file lists from tools/check_tree.py"
no_game_data() {   # <folder> [<allowed relative path>...]
  local dir="$1"; shift
  local bad
  bad=$(cd "$dir" && find . -type f | sed 's|^\./||' | while read -r f; do
    allowed=0
    for a in "$@"; do [[ "$f" == "$a" ]] && allowed=1; done
    [[ $allowed == 1 ]] && continue
    lower=$(printf '%s' "$(basename "$f")" | tr '[:upper:]' '[:lower:]')
    for g in "${game_ext[@]}"; do
      if [[ "$g" == .* && "$lower" == *"$g" ]] || [[ "$lower" == "$g" ]]; then echo "$f"; break; fi
    done
  done)
  [[ -z "$bad" ]] || die "game data or signing material in $dir: $bad"
}
scan_binaries() {   # <binary>...
  local exe
  for exe in "$game_exe" "$yr_exe"; do
    [[ -n "$exe" ]] || continue
    python3 -I tools/check_tree.py --game-exe "$exe" --scan "$@" >/dev/null ||
      { python3 -I tools/check_tree.py --game-exe "$exe" --scan "$@" | grep -v '^ok' >&2; die "the scan against $(basename "$exe") failed"; }
    say "scan: none of $(basename "$exe")'s sampled code/resource pieces in $(printf '%s ' "${@##*/}")"
  done
}
need_notices() {   # <licenses folder>
  local f
  for f in LICENSE ra2-rebuild-LICENSE.md ra2-decomp-COPYING.md ra2-decomp-LICENSE tibsun-LICENSE.md THIRD_PARTY.md \
           SOURCE.txt README.txt SDL3-LICENSE.txt; do
    [[ -s "$1/$f" ]] || die "$1/$f is missing"
  done
}
# The newest glibc symbol version the binary asks for, e.g. 2.42.
glibc_needed() { objdump -T "$1" | grep -oE 'GLIBC_[0-9]+\.[0-9]+' | sed 's/GLIBC_//' | sort -uV | tail -1; }
ver_le() { [[ "$(printf '%s\n%s\n' "$1" "$2" | sort -V | tail -1)" == "$2" ]]; }

# ---- the artifact ---------------------------------------------------------------------------------------------
say "Linux: $host_bin, ${engines[*]}"
app="$stage/RA2"
mkdir -p "$app/licenses" "$app/share/applications" "$app/share/icons/hicolor/256x256/apps"
install -m 0755 "$host_bin" "$app/ra2yr-native"
for e in "${engines[@]}"; do install -m 0644 "$e" "$app/$(basename "$e")"; done
install -m 0644 packaging/icon/ra2-ico-256.png "$app/share/icons/hicolor/256x256/apps/ra2.png"

# SDL3's licence ships with the Linux build too: it is linked against the distribution's shared object, so the notice
# is the same obligation as the Mac's.
sdl_licence=""
for f in /usr/share/doc/libsdl3-0/copyright /usr/share/doc/libsdl3-dev/copyright; do
  [[ -r "$f" ]] && { sdl_licence="$f"; break; }
done
if [[ -n "$sdl_licence" ]]; then
  packaging/notices.sh "$app/licenses" "$sdl_licence"
else
  say "WARNING: no SDL3 licence found (libsdl3-0 or libsdl3-dev not installed); packaging/notices.sh needs one"
  packaging/notices.sh "$app/licenses" "$root/THIRD_PARTY.md"
fi
need_notices "$app/licenses"
cp "$app/licenses/README.txt" "$app/README.txt"

# The program's glibc floor, asserted against what the README claims. The engines are checked too: a player loads
# them through ra2yr-native, so a newer requirement there fails just as hard.
for b in "$app/ra2yr-native" "$app/ra2-engine.so" "$app/yr-engine.so"; do
  need=$(glibc_needed "$b")
  [[ -n "$need" ]] || die "could not read a GLIBC_ symbol version out of $(basename "$b")"
  ver_le "$need" "$glibc_required" ||
    die "$(basename "$b") needs glibc $need but the release claims $glibc_required (raise RA2_LINUX_GLIBC and the README's, or fix the symbol)"
  say "glibc: $(basename "$b") needs $need (release claims $glibc_required)"
  # Nothing may come from outside the system's libraries: a build folder's path in an RPATH would not exist for a
  # player, and any other library would have to be bundled.
  if readelf -d "$b" | grep -qE 'RPATH|RUNPATH'; then
    [[ -z "$(readelf -d "$b" | awk '/RPATH|RUNPATH/{print}' | grep -v '\[/usr/lib\|\[/lib')" ]] ||
      die "$(basename "$b") keeps a run path that is not the system's: $(readelf -d "$b" | grep -E 'RPATH|RUNPATH')"
  fi
  missing=$(ldd "$b" | awk '/not found/{print $1}')
  [[ -z "$missing" ]] || die "$(basename "$b") needs libraries this machine lacks: $missing"
done

cat > "$app/share/applications/ra2.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=RA2
Comment=Red Alert 2 and Yuri's Revenge, natively
Exec=ra2yr-native --data-dir %f
Terminal=false
Categories=Game;StrategyGame;
Icon=ra2
DESKTOP

# The README the artifact carries states the same glibc the check above enforced; otherwise the tarball would tell a
# player a version the binaries do not actually run on.
grep -q "glibc $glibc_required or later" packaging/release/README.txt ||
  die "packaging/release/README.txt does not say \"glibc $glibc_required or later\": the artifact and its README must agree"

no_game_data "$app"
scan_binaries "$app/ra2yr-native" "$app/ra2-engine.so" "$app/yr-engine.so"
(cd "$stage" && tar --owner=0 --group=0 --numeric-owner -czf "$dist/RA2-linux-x64.tar.gz" RA2)
say "Wrote $dist/RA2-linux-x64.tar.gz ($(du -h "$dist/RA2-linux-x64.tar.gz" | cut -f1))"
(cd "$dist" && sha256sum RA2-linux-x64.tar.gz > SHA256SUMS-linux.txt)
say "glibc requirement recorded: $glibc_required (README's Linux row must say the same)"
