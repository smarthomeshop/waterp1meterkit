# WaterP1MeterKit for Home Assistant / ESPHome

![WaterP1MeterKit Logo](images/waterp1meterkit-logo.png)

WaterP1MeterKit combines P1 smart meter reading and water meter monitoring in a single ESPHome-based device for Home Assistant. It supports local operation, multiple hardware revisions, and WiFi or Ethernet connectivity depending on the hardware version.

Product page: https://waterp1meterkit.nl/en

## How It Works

The WaterP1MeterKit reads DSMR telegrams from the P1 port of your smart meter and pulse signals from a water meter sensor. That lets you track electricity, gas, and water with one device in Home Assistant. Belgian digital water meters that are exposed through the electricity meter over DSMR/MBus are supported as disabled-by-default DSMR water entities.

## Key Features

- Combined P1 energy and water monitoring in one device
- Support for energy, gas, and water usage tracking
- Temperature and humidity monitoring with HDC1080
- WiFi firmware for all hardware revisions, with Ethernet variants where supported
- PoE support on V2 and V3
- Fully local operation with ESPHome and Home Assistant
- V3 and V4 expansion support for add-ons such as a water leak sensor or door sensor

## Hardware Versions

We publish firmware for four hardware revisions.

| Version | Chip | Connectivity | Description |
|---------|------|--------------|-------------|
| V1 | ESP32 | WiFi and Ethernet | Original combined P1 and water monitor with fixed water sensor |
| V2 | ESP32 | WiFi, Ethernet, and PoE | Updated hardware with PoE support |
| V3 | ESP32 | WiFi, Ethernet, and PoE | Detachable water sensor, expansion support, and improved precision |
| V4 | ESP32-C6-WROOM-1-N8 | WiFi and Ethernet | ESP32-C6 based revision with 8 MB flash, W5500 Ethernet, updated pin mapping, and ESP-IDF firmware |

See the README in each version folder for hardware-specific details.

## Variants

We publish customer-facing WiFi and Ethernet firmware for each hardware revision.

| Hardware | Variant | Description |
|----------|---------|-------------|
| V1 (ESP32) | WiFi | Standard WiFi connectivity |
| V1 (ESP32) | Ethernet | Wired Ethernet connectivity |
| V2 (ESP32) | WiFi | WiFi firmware for PoE-capable V2 hardware |
| V2 (ESP32) | Ethernet | Wired Ethernet firmware for PoE-capable V2 hardware |
| V3 (ESP32) | WiFi | WiFi firmware for detachable-sensor V3 hardware |
| V3 (ESP32) | Ethernet | Wired Ethernet firmware for detachable-sensor V3 hardware |
| V4 (ESP32-C6) | WiFi | WiFi firmware for ESP32-C6 based V4 hardware |
| V4 (ESP32-C6) | Ethernet | W5500 SPI Ethernet firmware for ESP32-C6 based V4 hardware |

## WiFi Setup Hotspot

On WaterP1MeterKit V1 from 1.21, V2 from 1.22 and V3 from 1.21, the WiFi firmware offers a
five-minute setup window when the device has no saved WiFi network. This includes first use and a factory reset.
Use Improv over Bluetooth or USB. You can also use the temporary open `waterp1meterkit` setup network
in a trusted location. Stay close to your device and complete setup immediately.
The setup network closes when WiFi connects or the five minutes expire. If setup timed out before you saved a network,
power-cycle the device to try again. A router outage will not reopen the setup network after WiFi is configured.
To change a saved network without a factory reset, use Improv Serial over USB.

The firmware selector now starts on the installed variant. Select another variant explicitly to switch.

V4 and earlier firmware releases retain their previous setup instructions. For those releases only:

- Network name (SSID): `waterp1meterkit`
- Password: `waterp1meterkit`

## V4 Ethernet Updates

Before updating an older V4 Ethernet installation through Home Assistant, set
`Firmware Variant` to `Ethernet (local)` or
`Ethernet + SmartHomeShop App (cloud)`, matching the firmware actually installed.
Older V4 Ethernet builds could default to WiFi and offer the wrong image.

Fixed builds start on their compiled firmware variant and ignore a stale saved
selector choice. You can still select another variant after startup to switch
firmware deliberately. Existing older firmware needs the one-time selector
correction before it can download the fixed Ethernet image.

If a device has already switched to WiFi, connect it to WiFi through the setup
hotspot and select the matching Ethernet variant, or flash the correct image
through USB. Device names and Home Assistant identities are unchanged.

## Water Meter Total

WaterP1MeterKit stores an absolute water meter total so the reading survives reboots and firmware updates.

### Water Sources

WaterP1MeterKit supports two different water sources. Use only the one that matches your installation in Home Assistant.

| Source | Entity | Use when |
|--------|--------|----------|
| Pulse water sensor | Water Meter Total | You use the WaterP1MeterKit water sensor on an analogue/mechanical water meter |
| DSMR/MBus water meter | DSMR Water Consumed | Your digital water meter is linked to the electricity meter and appears in the P1 telegram, common in Belgium/Flanders |

The DSMR water entities are disabled by default to avoid duplicate water readings for users who use the included pulse water sensor. Belgian users can enable `DSMR Water Consumed`, `DSMR Water Equipment ID`, `DSMR Water Device Type`, and `DSMR Water Valve Position` in Home Assistant. The default DSMR water MBus ID is `2`; advanced ESPHome users can override `water_mbus_id` when their meter uses a different channel.

Additional DSMR gas MBus diagnostics are also available but disabled by default: `DSMR Gas Device Type`, `DSMR Gas Valve Position`, and `DSMR Gas Equipment ID Belgium`.

### Sensors

| Sensor | Description |
|--------|-------------|
| Water Total Consumption | Raw pulses since boot; suitable for Home Assistant Energy Dashboard |
| Water Meter Initial Value | Input value that matches the physical water meter reading |
| Water Meter Total | Initial value plus measured usage; represents the actual meter reading |
| DSMR Water Consumed | Disabled-by-default DSMR/MBus digital water meter reading |
| DSMR Water Equipment ID | Disabled-by-default DSMR/MBus water meter identifier |
| DSMR Water Device Type | Disabled-by-default DSMR/MBus water meter device type |
| DSMR Water Valve Position | Disabled-by-default DSMR/MBus water meter valve position |

### First-Time Setup

1. Read the current value on your physical water meter.
2. Enter that value in `Water Meter Initial Value` in Home Assistant.
3. Use `Water Meter Total` as the absolute meter reading going forward.

### Save Behavior

The device batches writes to reduce flash wear while keeping the reading reliable.

| Trigger | When | Save behavior |
|---------|------|---------------|
| Interval check | Every 5 minutes | Saves only if at least 50 liters changed |
| Shutdown | OTA, restart, factory reset | Always saves |

| Scenario | Water Meter Total | Maximum loss |
|----------|-------------------|--------------|
| OTA firmware update | Saved before reboot | 0 L |
| Manual restart | Saved before reboot | 0 L |
| Factory reset | Saved before reset | 0 L |
| Sudden power loss | Unsaved recent usage may be lost | About 50 L |

## Getting Started

1. Connect power with USB-C, or use PoE on V2 and V3 where applicable.
2. Devices ship pre-flashed with WiFi firmware by default.
3. Follow the [WiFi setup instructions](#wifi-setup-hotspot) for your version.
4. Switch to Ethernet firmware later from Home Assistant if needed.

Quick start guide: https://smarthomeshop.io/quick-start-waterp1meterkit

## Optional DSMR Reader Forwarding

All WaterP1 hardware versions use a 4096-byte UART receive buffer and a matching DSMR telegram buffer. This accommodates larger Belgian Fluvius telegrams that exceed the previous 1700-byte limit. These are RAM buffers; increasing them does not add flash writes or change water-meter checkpoints.

Advanced users can forward the raw P1 telegram to a local DSMR Reader instance by adopting the device in ESPHome and adding the optional package in `packages/dsmr-reader.yaml`.

```yaml
substitutions:
  dsmr_reader_host: "http://192.168.1.10:7777"
  dsmr_reader_api_key: !secret dsmr_reader_api_key

packages:
  smarthomeshop.waterp1meterkit:
    github://smarthomeshop/waterp1meterkit/waterp1meterkit-v3/waterp1meterkit-wifi.yaml@main
  smarthomeshop.dsmr_reader:
    github://smarthomeshop/waterp1meterkit/packages/dsmr-reader.yaml@main
```

Add the token to `secrets.yaml`:

```yaml
dsmr_reader_api_key: "your_dsmr_reader_api_token"
```

Use the matching `waterp1meterkit-v1`, `waterp1meterkit-v2`, `waterp1meterkit-v3`, or `waterp1meterkit-v4` package for your hardware and choose WiFi or Ethernet as needed. The DSMR Reader token is compiled into the ESPHome firmware, so keep custom YAML and secrets private.

## Optional SmartEVSE Feed

The kit can act as the mains meter of a [SmartEVSE v3](https://github.com/SmartEVSE/SmartEVSE-3) charger. It sends the current of each phase to the charger every second, or every 5 seconds while no car is connected, over the local network, so load balancing and solar charging keep working without Home Assistant, MQTT or internet. Adopt the device in ESPHome and add the optional package in `packages/smartevse.yaml`.

```yaml
substitutions:
  smartevse_host: "192.168.1.20"

packages:
  smarthomeshop.waterp1meterkit:
    github://smarthomeshop/waterp1meterkit/waterp1meterkit-v2/waterp1meterkit-ethernet.yaml@main
  smarthomeshop.smartevse:
    github://smarthomeshop/waterp1meterkit/packages/smartevse.yaml@main
```

Use the package that matches your hardware, WiFi or Ethernet; the V4 Thread firmware is not supported. The package needs ESPHome 2026.11 or newer. Then set `MAINS MET` to `API` in the SmartEVSE menu, and give the charger a fixed IP address. The smart meter must report voltage and power per phase, as DSMR 5 meters do.

The `SmartEVSE Feed` switch in Home Assistant turns the feed off. If the data stops, the SmartEVSE stops charging in Smart and Solar mode after about 11 seconds, so do not update the kit while the car is charging.

## Version History

- Customer-facing release notes: [CHANGELOG.md](CHANGELOG.md)
- GitHub Releases: https://github.com/smarthomeshop/waterp1meterkit/releases

## Repository Layout

```text
waterp1meterkit/
├── waterp1meterkit-v1/     # V1 ESPHome configurations
│   ├── base.yaml           # Shared configuration
│   ├── waterp1meterkit-wifi.yaml
│   └── waterp1meterkit-ethernet.yaml
├── waterp1meterkit-v2/     # V2 ESPHome configurations
│   ├── base.yaml
│   ├── waterp1meterkit-wifi.yaml
│   └── waterp1meterkit-ethernet.yaml
├── waterp1meterkit-v3/     # V3 ESPHome configurations
│   ├── base.yaml
│   ├── waterp1meterkit-wifi.yaml
│   └── waterp1meterkit-ethernet.yaml
├── waterp1meterkit-v4/     # V4 ESPHome configurations
│   ├── base.yaml
│   ├── waterp1meterkit-wifi.yaml
│   └── waterp1meterkit-ethernet.yaml
├── packages/               # Optional add-on packages
│   ├── dsmr-reader.yaml
│   └── smartevse.yaml
├── .github/workflows/      # Build and release automation
├── CHANGELOG.md            # Customer-facing firmware notes
└── images/
```

## Firmware Downloads

Pre-built firmware manifests are published on the `gh-pages` branch.

- V1 WiFi: `waterp1meterkit-v1-wifi-manifest.json`
- V1 Ethernet: `waterp1meterkit-v1-ethernet-manifest.json`
- V2 WiFi: `waterp1meterkit-v2-wifi-manifest.json`
- V2 Ethernet: `waterp1meterkit-v2-ethernet-manifest.json`
- V3 WiFi: `waterp1meterkit-v3-wifi-manifest.json`
- V3 Ethernet: `waterp1meterkit-v3-ethernet-manifest.json`
- V4 WiFi: `waterp1meterkit-v4-wifi-manifest.json`
- V4 Ethernet: `waterp1meterkit-v4-ethernet-manifest.json`

## Contributing

PRs and issues are welcome. Please keep changes modular and follow ESPHome best practices.

## Support

- Product info and guides: https://waterp1meterkit.nl/en
- Store: https://smarthomeshop.io
- Community and support: https://smarthomeshop.io/discord

## License

This project is released under the MIT License. See [LICENSE](LICENSE).

## Water meter persistence

All hardware versions use the checkpoint logic in
[`packages/water-persistence.yaml`](packages/water-persistence.yaml). Pulses are
counted in RAM, and a changed absolute `Water Meter Total` is flushed to flash
every five minutes, even when less than 50 litres have been used. No new pulses
means no water checkpoint write. Calibration and clean restarts/OTA also flush
the latest reading. An API reconnect alone does not reset the pulse counter.

`water_checkpoint_interval` can be overridden in an ESPHome configuration. The
shared preference write interval remains thirty minutes, but a water checkpoint
also flushes any other queued preferences. Existing global IDs/types and sensor
names are preserved so stored readings and Home Assistant entities remain
compatible. `Water Total Consumption` still restarts at zero after a device
reboot; `Water Meter Total` is the calibrated absolute reading.

A sudden power loss or crash can lose usage since the last successful checkpoint
(normally up to five minutes); pulses during downtime cannot be counted. The
uptime diagnostic helps confirm whether a disconnect was a device reboot. The
two-minute flow timeout is unchanged; session volumes and reset handling in Home
Assistant require fixes in the integration, independently of these checkpoints.

Run the storage regression checks with `python3 -m unittest discover -s tests`.
They compile and execute the actual checkpoint, calibration and meter-reading
lambdas using a local C++ compiler; no connected meter is required.

## Local firmware checks

With Python 3 and Docker Desktop running, use the pinned ESPHome 2026.7.3
container. This also builds ESP8266 firmware on Apple Silicon without installing
Rosetta. No local ESPHome installation or secrets file is needed.

```sh
# Run the water storage regression tests inside Docker.
python3 tools/check-firmware.py test

# Test the storage logic, validate every entrypoint and generate its C++.
python3 tools/check-firmware.py validate

# Test and compile the V4 Ethernet firmware (the default build).
python3 tools/check-firmware.py build

# Compile a specific variant, or pass multiple entrypoints in sequence.
python3 tools/check-firmware.py build waterp1meterkit-v4/waterp1meterkit-wifi-cloud.yaml
```

The same commands are available in the neighbouring `watermeterkit` repository.
The script reads the current local YAML, stages a copy with dummy credentials
and a dummy Thread dataset, and keeps logs, a JSON report and compiled binaries
under the ignored `.local-build/` directory. Developers' `secrets.yaml` files
are not copied. Test binaries contain dummy credentials and are not intended for
flashing; device tests require a separate build with the device's configuration.
Generated sources and compiler caches live in the local temporary directory
(to avoid Docker file-lock errors in Documents/iCloud folders). The first run
needs internet to download the container, toolchains and remote packages.
Subsequent builds reuse the caches.

## Home Assistant API encryption

The firmware supports a unique API encryption key provisioned at runtime. No shared key is compiled into manufacturer firmware. Until a key is provisioned, unencrypted clients can connect; compatible Home Assistant versions can automatically provision a key and then use encrypted connections. Other native API clients must use the same key once encryption is active.

Runtime-provisioned keys survive reboots and normal manufacturer OTA updates that preserve preferences, provided the target firmware also supports runtime API encryption. Factory resets, erased preferences, or firmware without encryption support do not provide this guarantee.

A key previously compiled into a custom YAML configuration is not automatically copied into runtime storage. Moving from a YAML key to manufacturer firmware requires a one-time provisioning/reconfiguration step; entering a key only in a Home Assistant connection form does not write it to the device. Keep using ESPHome Device Builder updates if that migration has not been completed.

This setting controls the local native ESPHome API. SmartHomeShop Cloud uses its separate HTTP token authentication. See the [ESPHome API documentation](https://esphome.io/components/api/#configuration-variables).
