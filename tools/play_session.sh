#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Record one played session: launch the game, and write start, end, exit code and duration to a
# stamped log when it quits, so a play test's length is measured by the wrapper rather than reported
# from memory. The game is not instrumented and its environment is not changed, apart from what the
# caller passes through.
#
#     tools/play_session.sh --data-dir "<game folder>" [options]
#
# Options:
#     --data-dir <dir>   the game folder holding ra2.mix and game.exe (required)
#     --binary <path>    program to run; default build/linux-one/ra2yr-native (both games in one)
#     --game <ra2|yr>    start game, passed as --game=; omitted for a single-game binary
#     --out <dir>        where the session logs go; default $XDG_STATE_HOME/RA2Native/play-sessions
#     -- <args>          everything after this is passed to the game unchanged
#
# The log holds START_ISO, START_EPOCH, END_ISO, END_EPOCH, EXIT_CODE and DURATION hh:mm:ss. The
# printed duration is wall clock from launch to exit, so it includes menus, movies and loading, not
# only the time spent in a mission. $PLAY_SESSION_BINARY, $PLAY_SESSION_GAME, $PLAY_SESSION_OUT and
# $PLAY_SESSION_DATA_DIR may stand in for the corresponding options.
set -u
cd "$(dirname "$0")/.." || exit 1

binary=${PLAY_SESSION_BINARY:-build/linux-one/ra2yr-native}
game=${PLAY_SESSION_GAME:-}
out=${PLAY_SESSION_OUT:-${XDG_STATE_HOME:-$HOME/.local/state}/RA2Native/play-sessions}
data=${PLAY_SESSION_DATA_DIR:-}
extra=()

while [ $# -gt 0 ]; do
    case $1 in
        --data-dir) data=${2:?--data-dir needs a folder}; shift 2 ;;
        --binary) binary=${2:?--binary needs a path}; shift 2 ;;
        --game) game=${2:?--game needs ra2 or yr}; shift 2 ;;
        --out) out=${2:?--out needs a folder}; shift 2 ;;
        --) shift; extra=("$@"); break ;;
        -h|--help) sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "play_session: unknown option $1 (see --help)" >&2; exit 2 ;;
    esac
done

[ -n "$data" ] || { echo "play_session: --data-dir is required" >&2; exit 2; }
[ -d "$data" ] || { echo "play_session: no such folder: $data" >&2; exit 2; }
[ -x "$binary" ] || { echo "play_session: not an executable: $binary" >&2; exit 2; }

mkdir -p "$out" || exit 1
stamp=$(date +%Y%m%d-%H%M%S)
log=$out/$stamp.log

{
    echo "session: $stamp"
    echo "binary: $binary --data-dir $data${game:+ --game=$game}"
    echo "START_ISO $(date -Is)"
    echo "START_EPOCH $(date +%s)"
} >"$log"

args=("$binary" --data-dir "$data")
[ -n "$game" ] && args+=("--game=$game")
[ ${#extra[@]} -gt 0 ] && args+=("${extra[@]}")

"${args[@]}" >>"$log" 2>&1
rc=$?

end=$(date +%s)
{
    echo "END_ISO $(date -Is)"
    echo "END_EPOCH $end"
    echo "EXIT_CODE $rc"
} >>"$log"

start=$(awk '$1 == "START_EPOCH" {print $2}' "$log")
secs=$((end - start))
printf 'DURATION %02d:%02d:%02d (seconds=%d)\n' $((secs / 3600)) $(((secs % 3600) / 60)) $((secs % 60)) "$secs" >>"$log"

echo "log: $log"
printf 'played %02d:%02d:%02d, exit code %d\n' $((secs / 3600)) $(((secs % 3600) / 60)) $((secs % 60)) "$rc"
exit "$rc"
