# SPEEDO development

This is the SPEEDO application repository for the 91 Firebird display project.
Development is authorized here; the frozen baseline is Avenger454/Base-4Inch.
Preserve the validated 720 x 720 display initialization, DSI compatibility wrapper and linker flags.
Do not modify Base-4Inch as part of gauge development.
Keep demo distances separate from persistent mileage.

## Default sweep style for future gauge designs

- Use a narrow, opaque bright red (#FF0000) radial needle spanning the space between the inner and outer blue arcs.
- Default width is 7 px on a 720 x 720 face; scale proportionally on other displays.
- Calibrate needle endpoints to each face's arcs and its angle mapping to the scale; do not reuse another face's radii blindly.
- Prefer this over a moving dash or animated filled arc unless the user requests another style.
- Preserve bounded old/new needle invalidation, local point coordinates, unchanged-value skips, and static backgrounds.
- Keep the slow 30-second up/down demo sweep unless requested otherwise.

## Cleanup branch architecture and handoff

Read STATUS.md before work. `feature/speedo-cleanup` is display/demo only.
Gateway owns vehicle acquisition and accounting; do not restore the removed
multi-ECU decoder, analog/GPS/tach acquisition, forwarding or local mileage code.
Live mode is deliberately unimplemented. Keep GAUGE_DEMO_MODE=1 and preserve
both pages, demo values/timing, all artwork/fonts, DSI wrapper/linker flags,
BSP and current sdkconfig unless the user explicitly changes that scope.
The retained tach-named UI compatibility symbols are inert; they are not an
engine input path. Preserve visual code/assets during this cleanup.

Run `python tests/run_host_tests.py` for demo/startup changes and `idf.py build`
in the configured ESP-IDF environment. Host stubs are not a firmware build or
visual validation. Do not flash/start hardware without authorization. Coordinate
future transport definitions with Gateway and DashControl_S3 before integrating.
Update STATUS.md after significant work with results, omissions and next steps.

## MPH precision

ui_speedo_set_speed takes float MPH. Keep needle precision independent of the
rounded central digits; do not restore the integer-readout early-return that
previously limited MAIN demo needle updates. Preserve pixel-endpoint caching
and test MAIN/BOOST page restoration. Report FPS changes only from measurements.

## Telemetry integration branch

On `feature/speedo-telemetry`, preserve the approved default demo and use
`SPEEDO_TELEMETRY_PREVIEW=ON` only to exercise transport-independent local
fixtures. Read [Gateway telemetry handoff](docs/GATEWAY_TELEMETRY_HANDOFF.md).
Independently track normalized input freshness; never equate missing values
with zero or use fixture distances as authoritative mileage. Gateway owns
source selection and persistent accounting. Do not restore vendor decoders.
Actual CAN IDs, P4 pins, Gateway TX, remote page controls and bench/live
wire rules require coordination and owner confirmation. Preserve all default
demo styling, needle precision and existing display/BSP setup. Run host
regression including preview expiry and UI flag tests; update STATUS.md.

## Authorized dedicated dashboard BENCH branch (2026-12-23)

Owner approved CAN1 dashboard, CAN2 MS3, CAN3 TurboLamik, and isolated
bench TX/RX support only. Read [DASH CAN contract](docs/DASH_CAN_082.md).
Maintain byte-identical dash_can.h and contract in all three branches.
No production origin frames, raw vendor forwarding, TCU controls or
change to persistent accounting. Gateway startup remains listen-only;
CAN1 bench TX requires explicit confirmation and timeout, CAN2/3 always
listen-only. SPEEDO CAN bench is opt-in, listen-only; preserve demo, preview,
artwork and exact display configuration. No physical flash or traffic by
this agent. Coordinate any new IDs/commands with affected repos; update
status and run all peer host tests after changes.

## 2026-12-23 — isolated DASH CONTROL / SPEEDO page integration

Read docs/DASH_PAGE_CAN.md. Owner requested Dash Control integration.
Only explicit build flags enable marked bench commands on CAN1: ID 0x510,
target SPEEDO, absolute ROAD/BOOST only. Preserve normal preview/demo,
screen artwork and startup sequencing. No TX to MS3/TCU; no remote
brightness, trans mode, persistence or OTA. No claim of delivered commands
without receiver evidence. Keep dash_page_can.h and DASH_PAGE_CAN.md
byte-identical between the two repos. Original telemetry contract remains
unchanged. Verify S3 UART mux and native USB console before wiring; keep
CAN disconnected at controller boot/flash. Update STATUS, run host tests,
and wait for owner hardware validation before merge.
