# SPEEDO status

## 2026-12-23 · DASH CONTROL / SPEEDO CAN page bench

Branch: feature/speedo-dash-control from a8dc76d (CAN bench).
New shared contract docs/DASH_PAGE_CAN.md; original CAN1 telemetry unchanged.
Opt-in bench only, ID 0x510 marker/version/target/page/reserved validation,
absolute ROAD and VAC/BOOST. No TCU, ECU, remote brightness or other
gauge commands; no changes to accounting, partition tables or flash config.
Dash Control uses NO_ACK single-shot nonblocking requests only on user
actions; no startup TX; label indicates unconfirmed submissions. Defaults
requests ROAD and opens SPEEDO submenu. SPEEDO remains listen-only, fixed
ROAD startup and remote selection with extra flag; normal demo and standalone
CAN rotation retained. On receiver queue discontinuity/fault, reset ROAD.
Waveshare 2.1 UART pins 43/44 verified in published schematic and interface
mapping; USB-UART mux requires native USB and primary USB Serial/JTAG console.
Disconnect Dash Control CAN at its boot/flash due to boot UART activity.
Actual board revision, mux, bus signals and SDK build not verified.
Host regression passed for both repositories: default startup/actions/demo,
new bench callbacks/sender frames/failure cases, page parser malformed
frames/queue reset, telemetry and existing cross-repo encoder/decoder tests.
Host stubs do not validate firmware linkage or display appearance. ESP-IDF
not available, no build/flash/touch/FPS or physical CAN traffic. Main untouched.
See docs/DASH_PAGE_CAN.md for exact flags, wiring and bench checklist.

## 2026-12-23 · Dedicated dashboard CAN BENCH

Branch `feature/speedo-can` from `c4c2a14ceb56b922dcff90c7b0a89820c05de16e`. Owner approved CAN1 dashboard,
CAN2 MS3, CAN3 TurboLamik and isolated bench-only transmitter/receiver
development. [Shared contract](docs/DASH_CAN_082.md) defines dedicated
standard IDs 0x500/501/502, 500 kbps, mandatory BENCH marker, independent
validity, per-ID sequence, explicit expiry and two separate bench buses.
Gateway and Simulator V0.8.2; SPEEDO matching CAN branch.
Waveshare XC-family official schematic/page 2 PCB layout verifies GPIO4/5
are on expansion header; preserve historical SPEEDO TX5/RX4, physical
board/silkscreen still needs local inspection. Previous branches unchanged.

Gateway default listen-only; confirmed temporary CAN1 no-ack single-shot
bench session stops on command, 120 s deadline, TX failure/timeout/bus
off, restoring listener if driver permits. CAN2/3 listen-only unchanged.
Gateway publishes CAN2 fresh MS3 VSS/MAP-minus-baro, and only existing
SIM trip/odo snapshots. Simulator adds DASH profile and dropout; old
profiles unchanged. SPEEDO opt-in receive-only build accepts marked bench
frames, ages independently, discards overflow/backlog, retains approved demo.

Host C regression suites passed, including exact bytes, driver-stub mode
switching/fault handling, receiver validation/backlog, old demo/profile
behavior, and pure cross-repo end-to-end integration. Tested file content
does not establish ESP-IDF compilation or physical timing/throughput.
No flash, physical traffic, sensor calibration, rendered pixels/FPS,
saved config, storage format, vehicle tune, control or real mileage change.
Owner should test the direct simulator-to-SPEEDO path then the isolated
two-bus Gateway path. Other gauge/control repos reviewed; no active wire
transport there; no modifications to those repos. The older Drive registry
still records RS485; contract supersedes it. Future production origin,
source selection and control/page IDs are explicitly deferred.


## 2026-12-23 · SPEEDO telemetry input preparation

Branch `feature/speedo-telemetry`, from user-accepted cleanup
`0da807e0892f3c84638789f18ed13bdb6722df87` (main is older).
Added a transport-independent normalized RAM-only speed/pressure/trip/odo
model with independent 500 ms or 2000 ms expiry and invalidation, and an
opt-in 40 s local preview using the real gauge callback. The default
30-second demo and approved fractional needle geometry remain intact.
Preview alone adds an amber BENCH/missing-field label and hides unavailable
digits/needles; preserves page selection and recovery. No local mileage
calculation, saved records, raw ECU decoding or vehicle control.

Reviewed Gateway V0.8.1 contract and DashControl cleanup status. Existing
Drive CAN registry still lists the retired RS485 plan; no accepted gauge
CAN IDs or confirmed P4 wiring. No particular Gateway bus or pins assumed.
[Handoff proposal](docs/GATEWAY_TELEMETRY_HANDOFF.md) records candidate units,
message layout and open decisions, without defining on-wire IDs or touching
Gateway TX or control repositories. User confirmation requested for bus and
P4 wiring. Actual transport deferred until coordination.

Host validation in Linux: original 120001-timestamp demo/startup regression
and exact fractional speed setter passed; new C tests passed for independent
expiry, zero, signed values, rejected timestamps/nonfinite values, source
reset, two complete preview loops, fake app startup and extracted actual
renderer visibility/page restoration/cache behavior. All warnings-as-errors
checks passed. No physical pixels, font coverage/placement, FPS/CPU,
hardware wiring, or ESP-IDF linkage validated. ESP-IDF unavailable; no flash.
No artwork, fonts, DSI compatibility, BSP or sdkconfig files changed.

Next: build existing demo and optional preview locally; verify missing
readings and recoveries, layout and MAIN/BOOST performance. Confirm bus,
GPIOs and coordinated dashboard wire contract before adding a CAN receiver
and isolated simulator sender. Keep main and cleanup unchanged.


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
