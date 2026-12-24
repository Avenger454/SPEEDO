# SPEEDO display application

The main bench baseline includes optional CAN telemetry and page control.
The next development phase is 0.9.0. See STATUS.md for the tested setup.

The accepted cleanup baseline makes SPEEDO a standalone display/demo application for the
1991 Firebird. It retains the existing 720 x 720 speed and vacuum/boost pages,
red needles, fonts, backgrounds, digital values and LVGL performance overlay.
The frozen `Avenger454/Base-4Inch` repository is not changed.

## Current behavior

The default build remains the approved demo (`GAUGE_DEMO_MODE=1`):

- Speed sweeps 0 to 80 to 0 over 30 seconds. The MAIN needle uses fractional
  MPH; the central readout retains nearest-integer MPH and unchanged-text skips.
- MAIN and BOOST pages alternate every 30 seconds.
- Pressure sweeps -20 inHg vacuum to +20 PSI boost and back.
- MAIN shows example Trip A 123.4 mi and odometer 004532 mi.
- The LVGL callback runs every 10 ms. Backlight setup remains 50%.

All readings are display-only examples. No CAN, sensor ADC, tach interrupt,
GPS, UART forwarding, lap timing, NVS mileage or odometer save task starts.
Demo distances are never persisted. A separately selected local telemetry
preview now exercises normalized input validity; actual Gateway CAN input
remains pending the agreed transport. Neither build starts a CAN driver.

## Build and visual check

Use the existing ESP-IDF 5.5.6 ESP32-P4 environment and board configuration.
Preserve local VS Code paths, COM port, sdkconfig, flash settings and partition
configuration. This cleanup does not retarget the board or update dependencies.

```
idf.py build
```

The validated display startup remains intact: two DMA-capable partial buffers,
BSP draw buffer size, and `display_dsi_compat.c` with both linker wrap flags.
The wrapper preserves the ESP-IDF 5.5.6 / P4 revision 3.x DSI clock correction.
The existing SDK defaults and visual assets are unchanged. After flashing under
separate authorization, compare both pages, needle endpoints, page transitions,
central digits, trip/odometer formatting, brightness and FPS/CPU overlay with
main. Firmware build and physical visual/performance checks remain pending.

## Host regression check

```
python tests/run_host_tests.py
```

Requires a host C compiler (`CC`, default `cc`). Compares the current demo
callback against the previous active callback from main `0445205` at 120001
timestamps: digital MPH, page, pressure and distance values are preserved while
needle input retains fractional MPH. A second harness compiles the actual
renderer speed setter against fake LVGL calls and checks rounding, fractional
motion, clamping and page restoration. Startup configuration is also checked. It does
not render the screen or replace an ESP-IDF build or hardware validation.

## Removed early architecture

Removed direct multi-ECU CAN autodetection and JSONs, analog sensor calibration,
tach capture and inferred gears, GPS/TinyGPSPlus, UART gauge packet forwarding,
lap timing, local odometer storage and obsolete build-generation paths.
Visual source/assets, including retained boot assets, remain available unchanged.

Future integration should consume verified Gateway display data. No new CAN or
Gateway-to-gauge protocol is defined here. Receiver validity, stale indications,
units, page control and authoritative trip/odometer ownership must be agreed
before adding live mode. See STATUS.md and AGENTS.md for the handoff.

## Opt-in telemetry preview

`feature/speedo-telemetry` starts from the user-validated cleanup branch, not
the older main. Build in the existing ESP-IDF 5.5.6/P4 environment:

```
idf.py -D SPEEDO_TELEMETRY_PREVIEW=ON build
```

The existing MAIN/BOOST visuals receive fractional MPH, signed gauge PSI,
absolute trip and odometer samples through a normalized RAM-only input model.
A BENCH label identifies this local fixture. Signals go missing and recover
independently over a 40-second cycle. Missing values hide their respective
digits/needle; no stale values are presented as zero. No wires are needed.
To return to the original demo explicitly set the CMake option OFF:

```
idf.py -D SPEEDO_TELEMETRY_PREVIEW=OFF build
```

See [Gateway telemetry handoff](docs/GATEWAY_TELEMETRY_HANDOFF.md) for
phase timings, validity assumptions and the outstanding CAN decisions.
No actual CAN IDs, GPIO assignments, page-control transport or real accounting
are implemented. Both baseline and preview host tests run via the same
`python tests/run_host_tests.py`. ESP-IDF and physical visual tests remain pending.

## Dedicated dashboard CAN BENCH (V0.8.2 contract)

Owner-approved assignment: CAN1 Dashboard, CAN2 MS3, CAN3 TurboLamik.
The [shared contract and two-bus bench procedure](docs/DASH_CAN_082.md)
records wiring, IDs, source validity, explicit start/stop and safety limits.
No real vehicle data publishing or control. Existing firmware defaults
and older branches remain intact. ESP-IDF and physical tests pending.

Build the optional receiver using
`idf.py -D SPEEDO_TELEMETRY_PREVIEW=OFF -D SPEEDO_CAN_BENCH=ON build`.
TXD GPIO5, RXD GPIO4 at the XC-family expansion header; verify silkscreen.
Default demo requires both options OFF.

## Isolated Dash Control page test (new branch)

See [DASH_PAGE_CAN](docs/DASH_PAGE_CAN.md) for CAN wiring, console setup,
opt-in flags and bench validation. Only SPEEDO ROAD and VAC/BOOST are
controlled. All other controls are local previews, no real vehicle TX.
The original preview/demo and standalone SPEEDO CAN bench remain available.
