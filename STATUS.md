# SPEEDO status

## 2026-12-18 · User confirmed matching page FPS

After the fractional-MPH needle change, the user reports “fps now matches boost”.
Record this as a user-observed pass for the MAIN/BOOST FPS disparity. The prior
reported baseline was MAIN 50 FPS / 30% CPU versus BOOST 100 FPS / 30% CPU.
The user did not provide a new exact FPS value, post-change CPU reading,
measurement duration or flashed image hash; do not infer these.

The published change was 1a1046fbda37e3ff4a813526067514c509ceb55b.
The result is consistent with the unequal needle-update precision identified
in source. It does not establish maximum rendering throughput or live-data
performance. No additional firmware changes, build, flash or hardware session
were performed by this agent. Keep the fractional needle and integer digits as
the accepted demo behavior. No merge to main has been performed.

## 2026-12-18 · Fractional MPH needle motion

User authorized smoother MPH needle motion after reporting MAIN 50 FPS / 30% CPU
versus BOOST 100 FPS / 30% CPU. This change addresses unequal input precision;
it does not establish the cause of the overlay difference or claim an FPS gain.

- Demo now passes unrounded floating-point MPH to ui_speedo_set_speed(float).
- Central digits retain the exact previous nearest-integer rounding and update
  only when their integer changes. The MAIN needle uses fractional MPH even
  while those digits stay unchanged; it remains capped at the 80 MPH scale.
- Retains current fractional MPH on page changes. BOOST still receives speed
  digits without moving its pressure needle from the speed setter.
- Existing pixel-endpoint caching and bounded old/new needle invalidation are
  unchanged. Styling, assets, fonts, scale, 30-second sweeps, 30-second page
  changes, callback period, display setup and example distances are preserved.
- Nonfinite/negative MPH is clamped to zero; digital upper limit remains 999.

Verification: host regression passed at 120001 timestamps, preserving old digital
speed/page/pressure/distance values while checking new fractional speed input.
A host harness compiles the actual renderer setter and passes fractional motion
within the same displayed integer, rounding boundaries, needle/digit limits,
nonfinite input, BOOST isolation, page restoration and unavailable-widget cases.
The geometry/invalidation function is byte-identical to the prior version.
Warnings-as-errors tests and git diff --check passed. ESP-IDF is unavailable;
no firmware build, flash or on-device FPS/CPU measurement was performed.

VS Code next: pull feature/speedo-cleanup, run idf.py build, and test the image
on the same board/settings under the existing authorization workflow. Compare
needle smoothness and FPS/CPU on each page over at least two page changes. Keep
integer readouts and endpoint positions unchanged. Record results before
claiming that the FPS disparity is fixed. No live Gateway path was added.

## 2026-12-18 · Demo performance observation and source review

User reports MAIN/MPH approximately 50 FPS at 30% CPU, BOOST approximately
100 FPS at 30% CPU. These are user-observed overlay readings, not a timed
capture or independent CPU measurement. This supersedes the earlier lack of
reported FPS/CPU values; exact flashed image and observation duration remain
unrecorded.

Source finding: main/main.c rounds demo speed to integer MPH before calling
ui_speedo_set_speed. That setter skips both digital and needle updates until
integer MPH changes. At 0..80 over 15 seconds this is about 5.33 needle updates/s
with 3-degree steps. BOOST rounds pressure to tenths and updates independently,
about 26.67 input steps/s over -20..20 in 15 seconds, with 0.45-degree steps.
Pixel-coordinate caching can further reduce actual draw updates.

Thus the demos do not have equivalent invalidation workloads. The 2:1 overlay
difference alone does not establish a rendering bottleneck or a throughput
regression. Earlier speculation about greater MAIN rendering cost is unproven.
Static trip/odometer text already skips unchanged values; it is not rewritten
every timer tick.

Next: independently measure callback, changed needle geometry, invalidated area,
render/flush timing and actual refresh counts per page at equivalent motion
rates. A possible follow-up is fractional MPH needle positioning with integer
central digits retained, but this has NOT been implemented by this review.
No code, visual, timing, build, flash or hardware changes were made.

## 2026-12-18 · User reported demo visual pass

The user flashed the cleanup build and reported “initial flash looks good in
demo”, then confirmed “looks good” after the requested MAIN/BOOST review.
Record this as a user-reported visual acceptance of the cleanup demo.

The published code revision at handoff was
64618b88059e63ed184cea51ef9782b54fd05aa5. The exact flashed binary/hash, build
log, observation duration and measured FPS/CPU values were not supplied.
No new automated build or hardware session was performed by this agent.
Live Gateway inputs remain unimplemented. No merge to main is recorded here.

Next: retain this accepted visual baseline while preparing the separately
reviewed Gateway receiver. Record quantitative performance when available.

## 2026-12-18 · Display cleanup for Gateway integration

Branch: `feature/speedo-cleanup`. Baseline: main
`04452051e7666f5de2dbb80cbfeb22f37c5e4036`.

User scope: remove unused/incompatible early-project code, retain every visual
and the current demo behavior. This is a display-only cleanup, not live-input
integration. Gateway/CAN-Simulator and the other three gauges are unchanged.

### Implemented

- Reduced main/main.c to display initialization and the existing demo callback.
- Removed analog/tach/GPS acquisition, inferred gears, legacy direct ECU CAN
  decoder/autodetection and JSONs, UART forwarding, lap timer and local NVS
  odometer accumulation/save code. Removed the unused TinyGPSPlus component.
- Simplified the component build to display sources/assets. Removed generated
  protocol-list creation, unused legacy component.mk and alternate UI CMake.
- Demo remains enabled. Disabling its macro produces an explicit build error;
  there is no silent fallback to obsolete live sensor code.
- Preserved screen rendering, red needle geometry/optimization, both face files,
  fonts, boot assets, BSP implementation, display DSI wrapper, linker flags,
  tracked sdkconfig, sdkconfig.defaults and partition settings.
- No hardware/peripheral initialization remains except the existing BSP display
  setup. Demo values cannot update local mileage or Gateway production records.

### Verification

- Host C test passed with warnings as errors: compared old/new demo outputs at
  120001 millisecond timestamps over two full MAIN/BOOST cycles. Checks page,
  MPH, pressure, trip and odometer values, sweep endpoints and page rollover.
- Fake BSP/LVGL test confirms existing buffer configuration, 10 ms callback,
  backlight-off call, 100 ms delay and 50% brightness.
- 34 retained visual/BSP/display/config files are byte-identical to baseline.
  This includes all visual sources and assets; only unused UI CMake was removed.
- CMake source/asset existence and removal of obsolete build references checked.
- git diff --check passed.
- ESP-IDF is not installed here: firmware build NOT run. Host tests do not
  establish SDK linkage, rendered pixels, FPS, CPU usage or board behavior.
- No flashing, serial session, physical testing or persistent-record writes.

### VS Code next steps

1. Save local work, fetch and check out feature/speedo-cleanup.
2. In the configured ESP-IDF 5.5.6 shell, run idf.py build for esp32p4.
   Keep current sdkconfig, board settings and local port configuration.
3. After authorized flashing, compare visuals against baseline: MAIN and BOOST
   pages, slow sweeps, central MPH on both pages, example distances, needles,
   units, transitions, FPS/CPU overlay and brightness. Observe at least 60 s.
4. Record build/flash revision, visual findings and performance in this file.
5. Add the future Gateway receiver separately after coordinating transport,
   payload, stale-data handling, units and control-page protocol. No gateway
   receiver or direct simulator compatibility is claimed by this branch.
