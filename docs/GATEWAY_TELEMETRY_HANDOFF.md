# SPEEDO telemetry handoff — historical pre-transport candidate

**Superseded for the isolated bench network by [DASH_CAN_082.md](DASH_CAN_082.md).**
Owner approved assignments and isolated TX/RX on 2026-12-23. The sections
below describe the earlier preview-stage proposal, not current CAN behavior.

This document is a coordination proposal, **not an agreed wire protocol**.
The implementation on `feature/speedo-telemetry` is a local preview of
transport-independent normalized inputs. It emits/receives no CAN frames.

## Reviewed baselines (2026-12-23)

- SPEEDO: `feature/speedo-cleanup` at `0da807e0892f3c84638789f18ed13bdb6722df87`,
  which contains the user-accepted fractional-MPH demo change. Main is older.
- Gateway: `feature/v0.8.1` at `1ccb7dfc3f8d96e9f84b7457aca10ea23215d894`.
  Its [telemetry contract](https://github.com/Avenger454/Gateway/blob/feature/v0.8.1/docs/TELEMETRY_081_CONTRACT.md)
  describes raw vendor receive-only groups, no display TX.
- CAN-Simulator: V0.8.1 vendor-frame drive profiles; no dashboard frame
  generator. Keep its existing benchmark and tune profiles unchanged.
- DashControl_S3: `feature/dash-control-cleanup` at
  `cffae0f3c9f582f666a6c2d894b70d1107a3775c`. Control selections are local
  previews, not agreed remote commands.
- Drive `91_Firebird_CAN_Message_Registry.xlsx` still records an older
  planned RS485 display network. It does not supply gauge CAN IDs.
  The later design decision is CAN; registry and peer repositories need
  a coordinated update after the transport is agreed.

## Normalized interface implemented here

| Signal | Engineering unit | Preview expiry (inclusive) | Owner / qualification |
|---|---|---:|---|
| Speed | fractional MPH | 500 ms | Gateway selects verified speed source; zero can be valid |
| Pressure | signed gauge PSI | 500 ms | Gateway computes from calibrated MAP minus baro; negative rendered as inHg |
| Trip | absolute miles since reset | 2000 ms | Gateway; no local accumulation or reset |
| Odometer | absolute total miles | 2000 ms | Gateway; never seed from fixture/demo values |

Local timestamp is monotonic arrival time, each signal independently
received/valid/stale. An explicitly invalid or nonfinite/out-of-range report
clears validity; old timestamps are rejected. Preview representability guards
are 0..999 MPH, -20..100 gauge PSI, 0..9999.9 trip miles, 0..999999 odometer
miles. These are not validated car limits or ECU calibration; the existing
renderer still caps the needle at its approved scale endpoints.

The current Gateway tune enables MS3 groups 0/2/3 only. VSS group 42 is
optional/off, and GPS/fallback/source arbitration are Gateway decisions.
Never decode raw MS3 frames in SPEEDO or promote simulation accounting to
vehicle mileage.

## Decisions required before actual CAN implementation

- Confirm dedicated dash bus (proposed Gateway native CAN1, with CAN2/3
  for ECU/TCU), bus rate (proposed 500 kbps) and actual P4 TXD/RXD connector
  routing; do not reuse S3 pin numbers.
- Confirm reserved standard ID range for the dedicated dashboard network
  including other gauges and DashControl; inspect all peer senders before
  allocating exact IDs.
- Candidate dynamics message (ID TBD, standard DLC8, 20–50 Hz):
  version byte; validity/bench-origin flags byte; U16 speed in tenths MPH;
  S16 gauge pressure in hundredths PSI; sequence byte; reserved byte.
  Candidate trip/odometer messages (IDs TBD, separate DLC8, 2–5 Hz):
  version; validity/bench-origin flags; sequence; reserved; U32 absolute
  distance in tenths miles. Proposed multi-byte byte order is big-endian.
  Explicitly reject wrong version, type, length, reserved bits and stale
  records. Agree units, rollover, loss and restart semantics and bench/live
  origin gating with all peers before coding wire IDs or changing TX.
- Agree page-change routing/addressing, acknowledgment and fixed MAIN
  startup with DashControl separately. No new page or transmission
  commands are implemented; production will not auto-rotate pages.
- Authorize any Gateway TX and actual receiver wiring separately. Keep
  V0.8.1 listen-only and all vehicle/TCU/persistent writes disabled.
- Add an isolated simulator dashboard fixture and test it against the
  agreed adapter before Gateway production publication. Reuse the tested
  input model rather than reintroducing old multi-ECU logic.

## Local preview sequence (no CAN)

Default build remains existing demo. To deliberately exercise the new
input API, use `idf.py -D SPEEDO_TELEMETRY_PREVIEW=ON build` on esp32p4.
The 40 s synthetic loop begins MAIN, then switches to BOOST at 20 s and
back to MAIN at 35 s. It is conspicuously labeled BENCH, not vehicle data.
All times are approximate phase boundaries; validity only changes after
expiry where a signal is suppressed.

| Time | Exercise |
|---|---|
| 0–1 s | all missing, no false zeros or needles |
| 1–6 s | valid zero MPH, negative gauge pressure, example absolute distances |
| 6–14 s | fractional speed ramp 0 to 65.1 MPH, pressure ramp -8 to +12 PSI |
| 11–14 s | trip updates stop; after 2 s only trip becomes unavailable |
| 14–17 s | speed updates stop; after 500 ms speed becomes unavailable |
| 17–20 s | recovery, 65.1 MPH |
| 20–25 s | BOOST, 65.1 MPH and +12 PSI |
| 25–28 s | pressure updates stop; speed stays visible, boost needle hides |
| 28–35 s | recovery |
| 35–40 s | MAIN; all updates stop and each channel expires independently |

Trip/odometer labels and relevant needle/digits are hidden when missing;
the BENCH line identifies missing fields. Recovered readings redraw normally.
Ordinary demo has no added label and performs its original 30 s page cycle.
Switch back with `idf.py -D SPEEDO_TELEMETRY_PREVIEW=OFF build` (explicit OFF
because CMake caches options). No real mileage is used in this test.
