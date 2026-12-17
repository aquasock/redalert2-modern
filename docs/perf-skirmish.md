# Scripted skirmish performance notes (2026-12-15)

A quick profile of the current Linux build (`build/linux-one`, `main` at `ebe4826`)
using the port's own diagnostics, on a 1280x720 windowed skirmish with sound on
(PipeWire, 44.1 kHz stereo) and `[Audio] SoundVolume=VoiceVolume=ScoreVolume=1.0`.
No code was changed for these runs.

## Setup

- Binary: `build/linux-one/ra2yr-native` (combined host), `--game=yr` with
  `--data-dir ~/.yrcombined` and `--game=ra2` with `--data-dir ~/Games/RedAlert2`.
- Window and mode: 1280x720 (`RA2_NATIVE_WINDOW_SIZE=1280x720`,
  `[Video] ScreenWidth=1280`, `ScreenHeight=720`, `AllowHiResModes=yes`).
- Enhancements at defaults for a test run: `zoomgestures=off`, vsync off, sharp
  scaling, HD vehicles off, menu fill off.
- Script: the real menus (Single Player -> Skirmish -> Start Game), then H, a
  drag-select and a right-click at 20 s and again at 36 s; 75 s wall clock,
  movies skipped, `-CD.`, no `-noaudio`.
- Diagnostics: `RA2_NATIVE_FPS_LOG=1`, `RA2_NATIVE_PRESENT_TRACE=1`,
  `RA2_NATIVE_PRESENT_COUNT=1`, `RA2_NATIVE_LOOP_LOG=1` (YR),
  `RA2_NATIVE_AUDIO_LOG=1`, `RA2_NATIVE_PERF_LOG=1`, `RA2_NATIVE_HD_STATS=1`.
- Uncapped runs add `RA2_NATIVE_UNCAPPED=1` and `[Skirmish] GameSpeed=0`.

The logs are in `/tmp/perf-skirmish/{yr,ra2}/` on the machine that ran them
(disposable); the numbers below are the summary.

## Capped (default pacing)

| | YR | RA2 |
| --- | --- | --- |
| Game loop | 62.45 fps mean (62.3-62.5), 16.0 ms/frame | 62.4 fps mean (62.2-62.5), 16.0 ms/frame |
| Present rate | 57.7/s median (41.8 first partial s, then 57.4-57.8) | 31.3/s median (24.9 first partial s, then 31.2-31.7) |
| `present-trace` frames/s | 55 of 57 samples at 62-63; first sample 12 (loading) | 55 of 56 samples at 62-63; first sample 49 (loading) |
| `called`/s | ~565 (133 first sample) | ~125 (97 first sample) |
| `held=1` | 0 | 0 |
| `primary_locked=1` (YR) | 0 of 56 lines | n/a |
| Audio peaks | 4,181-32,767 (mean 18,952) | 8,261-32,768 (mean 25,035) |
| Startup to first frame | 17.99 s | 18.08 s |

No dropped second once play started in either game. RA2's present rate is about
half of YR's on the same window and script; the game loop is identical.

## Uncapped (`RA2_NATIVE_UNCAPPED=1`, `[Skirmish] GameSpeed=0`)

An intermediate run with YR's setup still at `GameSpeed=1` stayed at 62.5 fps
with `UNCAPPED=1` set: at a non-fastest game speed the original `Sync_Delay` /
`FrameTimer` pacing still applies, and `RA2_NATIVE_UNCAPPED` only bypasses the
16 ms floor at GameSpeed 0.

| | YR (GameSpeed 0) | RA2 (GameSpeed 0) |
| --- | --- | --- |
| Game loop | ~3,276-3,774 fps (~0.26-0.30 ms/frame); 25,772 frames in ~8 s | 4,592, 4,447, 3,497 fps in the three full seconds (~0.22-0.29 ms/frame); 12,725 frames before `game-over` (player loses at frame 12,725) |
| Present rate | ~55/s (43-59), display-bound | ~53/s (29.8-59.3), display-bound |
| Faults / `primary_locked=1` | none / 0 | none |

At the 62.5 fps cap each engine has roughly 50x frame-time headroom in this
early skirmish (8-10 starting units, 1280x720, no HD vehicles, vsync off).

## Limits of these numbers

- `FPS_LOG` and `PRESENT_TRACE` are 1 s and 5 s averages; there is no per-frame
  frametime histogram, so sub-second micro-stutters are not measured.
- Only the opening skirmish was tested; late-game unit counts and the HD vehicle
  modes were not.
- No symbol-level profile: `perf` is blocked on this machine
  (`perf_event_paranoid=4`) and the build is Release without `-g`.
- RA2's lower present rate (~31/s against YR's ~58/s) was flat in every sample
  and is recorded as an observation, not explained.

## Software renderer (`-DRA2_NATIVE_SOFTWARE_RENDER=ON`, `build/linux-soft`)

Same 1280x720 windowed setup (capped 62.5 fps target; uncapped at `[Skirmish] GameSpeed=0`),
with `build/linux-soft` rebuilt from current source and each run logging
`host: renderer "software"`:

| | YR | RA2 |
| --- | --- | --- |
| Capped game loop | 62.5 fps mean (62.4-62.5); presents 56.5/s mean (57.8 after the first sample) | 62.5 fps mean (62.4-62.5); presents 31.0/s mean (31.7 after the first sample) |
| Uncapped loop (GameSpeed 0) | 3,782 then 3,249 fps (partial closing second 897); 9,524 frames | 4,665, 4,402, 3,156 fps; 12,423 frames before `player loses` |
| Uncapped presents | ~55/s (30.2-59.2), display-bound | ~52.5/s (29.9-59.2), display-bound |
| Faults / `primary_locked=1` | none / 0 | none |

The software path cost nothing measurable at 1280x720: capped is identical to the
hardware (OpenGL) runs, and uncapped is within a few percent of them in both games.

## Fullscreen 1920x1080, Enhanced preset with every enhancement on (HW vs SW)

A real 1920x1080 X11 display, fullscreen (`Alt+Return`; `_NET_WM_STATE_FULLSCREEN`, window
1920x1080), `[Video] ScreenWidth=1920 ScreenHeight=1080 AllowHiResModes=yes`,
`RA2_NATIVE_ENHANCEMENTS="preset=enhanced,uisize=2,mapzoom=2,moviescale=on,zoomgestures=on,hdvehicles=3"`:
vsync on, smooth scaling, menu fill backdrop, queue five on, interface 2x, map zoom 2x,
scale movies on, wheel zoom on, HD vehicles 3x. Sound on PipeWire with
`SoundVolume=VoiceVolume=ScoreVolume=1.0`. Same 75 s scripted skirmish; Controls left
Classic (input behaviour, not graphics). HW = `build/linux-one` (OpenGL),
SW = `build/linux-soft` (software renderer).

| Run | fps (5 s averages after load) | Game frames (~57 s) | Presents/s | HD pass |
| --- | --- | --- | --- | --- |
| HW YR | 62.2-62.5 (first window 55.1) | 3,542 | ~56 | 3x work 8.39 ms, over 8.00 ms budget: 2x |
| HW RA2 | 61.2-62.4 (first 60.3) | 3,509 | ~41.5 | 3x work 8.20 ms, over budget: 2x |
| SW YR | 62.2-62.5 (first 52.9) | 3,511 | ~55 | 3x work 8.47 ms, over budget: 2x |
| SW RA2 | **55.5, 55.9, 56.6, 56.3, 55.5, 55.3, 54.6, 54.5, 54.6, 54.7, 54.7** | **3,138** | ~55 | 3x kept (no budget line) |

- **HW mode held the 62.5 fps cap in both games** with all enhancements on (no reading
  below 61.2 after loading); `primary_locked=0`, no faults, audio peaks 4,294-32,768.
- **SW mode**: YR held 62.5 fps, but **RA2 with the software renderer did not hold the
  cap**: it settled at ~54.5-56 fps (~18 ms/frame), about 11% below the cap.
- The HD vehicle pass drops 3x to 2x when it exceeds its 8 ms budget; that happened in
  HW YR, HW RA2 and SW YR. In SW RA2 there was no budget line — 3x stayed active — and
  that extra work combined with the software renderer is what pushed RA2 below the cap.
  The software renderer alone (fullscreen 1080p, smooth scaling, interface 2x, map zoom
  2x) kept up at 62.5 fps in YR.
- Present rate under the fullscreen enhanced layout: YR ~56/s (HW) and ~55/s (SW);
  RA2 ~41.5/s (HW) and ~55/s (SW). Startup to first frame 18.0-18.8 s in all four runs.
