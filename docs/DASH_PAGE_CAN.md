# Dashboard CAN page control — isolated bench v1, 2026-12-23

Extends the dedicated dashboard CAN1 500 kbps bench contract without changing
the existing 0x500/501/502 telemetry (Gateway/CAN-Simulator v0.8.2). CAN2
MS3 and CAN3 TurboLamik remain listen-only and physically separate. No
vehicle TX, raw TCU frames, mode changes, brightness broadcast, OTA or
persistence. Do not connect this bench firmware to a vehicle network.

## Hardware — verify actual board revision first

Waveshare [ESP32-S3-Touch-LCD-2.1 interface mapping](https://docs.waveshare.com/ESP32-S3-Touch-LCD-2.1?variant=ESP32-S3-Touch-LCD-2.1)
and [schematic](https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-2.1/ESP32-S3-Touch-LCD-2.1_schematic_diagram.pdf)
show UART TX GPIO43 and RX GPIO44 on the 4-pin UART connector and 12-pin
expansion connector. They do not overlap current LCD/touch/I2C pins.
The schematic shows U10 FSUSB42UMX switching UART0 between the external UART
connector and CH343 USB-UART bridge, selected by the USB-UART port VBUS.
Use the **native USB** connector for power/USB Serial-JTAG monitoring during
CAN operation; leave the USB-UART connector disconnected. Confirm the
actual board's pin labels, mux operation, 3V3 and ground before connection.
Do not apply 5 V to SN65HVD230. Use 3.3 V logic and supply.
UART0 ROM/bootloader output can appear on TX before the app claims it.
For this isolated bench, leave CANH/L disconnected from Dash Control
while powering/rebooting/flashing it; connect the bus only once its UI
has started. Disconnect before reboot/flash. Production TX gating/boot
electrical behavior remains unresolved.

| Dash Control UART header | SN65HVD230 |
|---|---|
| TXD (GPIO43) | CTX/D |
| RXD (GPIO44) | CRX/R |
| 3V3 | VCC |
| GND | GND |
| GND | RS if exposed |

SPEEDO is unchanged: GPIO5 TX to CTX, GPIO4 RX to CRX; 3V3, ground.
CANH-to-CANH, CANL-to-CANL, common ground. Two 120-ohm resistors at
physical ends (about 60 ohms power off); no termination on middle nodes.
Do not connect the 3V3 rails of separately powered boards.

## Wire contract

Standard CAN ID 0x510 (1296 decimal), DLC 8, standard data frame only.
Reserved for Dash Control page selection on the isolated downstream CAN bus.
Byte 0 version 1; byte 1 exactly 0x80 (BENCH); byte 2 target 1 (SPEEDO);
byte 3 absolute page (0 ROAD/MAIN, 1 VAC/BOOST); bytes 4,5 reserved zero;
byte 6 rolling 8-bit request sequence (diagnostic only); byte 7 reserved zero.
All other target/page/flag/length/format/version values are rejected.
Absolute requests are idempotent. No authentication or request acknowledgement;
NO_ACK TX submission is not delivery or application confirmation. No request
is sent at startup, no repeating command and no automatic retries. Exactly one
Dash Control sender; no Gateway forwarding. Keep this header identical between
DashControl_S3 and SPEEDO; original dash_can.h and 0x500-0x502 are unchanged.
Page state is not persisted. SPEEDO starts ROAD; retained valid request holds
until next command, reset, or receiver stall/overflow/controller fault returns
ROAD. Telemetry retains independent freshness and missing-data behavior.

## Opt-in build and bench

Branches: DashControl_S3 feature/dash-control-can; SPEEDO
feature/speedo-dash-control (based on feature/speedo-can).
Default builds preserve original local preview/demo; only explicit flags
enable page control. Preserve local SDK display, PSRAM and COM settings.

1. Dash Control, isolated with CAN disconnected: in the existing ESP-IDF
   environment run `idf.py menuconfig`. Under Component config > ESP System
   Settings > Channel for console output, choose USB Serial/JTAG Controller
   as the PRIMARY console, not UART. The CAN source intentionally rejects
   the UART console build. Native USB Serial/JTAG port for logs/monitor;
   USB-UART may be used for initial flashing with CAN disconnected, but
   unplug it during CAN operation. No committed sdkconfig edits.
2. Dash Control: `idf.py -D DASH_CONTROL_CAN_BENCH=ON build`.
   Flash only the intended board. Normal preview: flag OFF.
3. SPEEDO: `idf.py -D SPEEDO_TELEMETRY_PREVIEW=OFF -D SPEEDO_CAN_BENCH=ON -D SPEEDO_CAN_CONTROL_BENCH=ON build`.
   Flash only intended P4. The extra flag disables prior automatic 30-second
   page rotation; standalone CAN without this flag retains rotation.
4. Boot both with the Dash Control bus disconnected. After UI startup,
   connect Dash Control and SPEEDO on isolated CAN1. Test GAUGES > SPEEDO,
   press either arrow to select ROAD or VAC/BOOST; only those two pages
   cycle. Observe actual gauge page and serial logs. Without a telemetry
   sender the page changes but values stay missing (correct behavior).
   DEFAULT PAGES sends ROAD to SPEEDO and returns to its page menu.
   Other gauge pages, transmission mode 1..8 and remote settings stay local;
   local night/brightness still work. UI labels requests unconfirmed, not
   remotely acknowledged. Failed requests can be retried by toggling pages.
5. Add the existing simulator as a middle node, profile dash, scenario cruise,
   bitrate 500, rate 30, reset, start. Test both pages while receiving data;
   stop simulator and verify 0.5 s dynamics / 2 s distances expire. Verify
   page still selectable, no fake zeros. Verify startup ROAD and demo mode.
6. Capture console init and submission messages on Dash Control, page applied
   logs on SPEEDO, touch/visual/FPS results and confirm no CAN TX for mode
   selections, other gauge previews or local brightness. If no page response
   check UART mux, console configuration, termination, wiring and branch flags.
   No ESP-IDF build or physical test was performed by this agent.

Future: verify electrical boot gating, real bidirectional acknowledgement,
production control routing, gauge-specific page mappings, brightness and
CAN OTA/recovery. No production or TurboLamik commands until verified.
