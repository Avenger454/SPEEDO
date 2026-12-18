# SPEEDO main screen

Based on hardware-validated Base snapshot bfc78df. Uses the supplied main-screen
artwork with native LVGL MPH, Trip A and odometer values, and a red perimeter marker.
The silver bezel is cropped outside the 720 x 720 screen. The duplicate 70 in the
reference is covered; the remaining 0 through 80 labels are calibrated to the marker.

GAUGE_DEMO_MODE=1 remains enabled: 30-second 0..80..0 MPH sweep, Trip A 123.4 mi,
ODO 004532 mi. Demo values do not change persistent mileage.
Live Gateway input is not implemented on feature/speedo-cleanup. The old
GPS/CAN and local mileage paths have been removed; disabling demo mode is
explicitly rejected at build time.

Build using ESP-IDF 5.5.6. The validated DSI compatibility fix is retained.
Full firmware build and on-device visual/performance checks are still required.

The MPH needle now uses fractional speed while central digits retain integer
rounding. Existing needle geometry and pixel-endpoint caching are unchanged.
Reported pre-change overlay: MAIN 50 FPS / 30% CPU, BOOST 100 FPS / 30% CPU.
Post-change on-device FPS/CPU and visual checks are pending.
