# Changelog

All notable customer-facing firmware changes for WaterP1MeterKit are tracked in this file.

This changelog starts on 2026-04-14. Earlier firmware versions existed before that date, but they were not tracked in a customer-facing changelog.

## [Unreleased]

- Add customer-facing firmware notes here before merging a PR.

## [WaterP1MeterKit V4 1.22] - 2027-01-02

- Choose **P1 Update Interval** in Home Assistant under Configuration. The default is 1 second. Choose 2, 5, 10 or 30 seconds to reduce updates for individual numeric P1 sensors. The device saves your choice across restarts.
- The reader waits at least one second between requests. Slower meters keep their own reporting pace. Longer intervals can hide brief power peaks.
- Cloud reporting and the existing gas reading safeguards keep working independently of this setting.
- The separate Thread configuration keeps its five-second request interval.

## [WaterP1MeterKit V3 1.22] - 2027-01-02

- Choose **P1 Update Interval** in Home Assistant under Configuration. The default is 1 second. Choose 2, 5, 10 or 30 seconds to reduce updates for individual numeric P1 sensors. The device saves your choice across restarts.
- The reader waits at least one second between requests. Slower meters keep their own reporting pace. Longer intervals can hide brief power peaks.
- Cloud reporting and the existing gas reading safeguards keep working independently of this setting.

## [WaterP1MeterKit V2 1.23] - 2027-01-02

- Choose **P1 Update Interval** in Home Assistant under Configuration. The default is 1 second. Choose 2, 5, 10 or 30 seconds to reduce updates for individual numeric P1 sensors. The device saves your choice across restarts.
- The reader waits at least one second between requests. Slower meters keep their own reporting pace. Longer intervals can hide brief power peaks.
- Cloud reporting and the existing gas reading safeguards keep working independently of this setting.

## [WaterP1MeterKit V1 1.22] - 2027-01-02

- Choose **P1 Update Interval** in Home Assistant under Configuration. The default is 1 second. Choose 2, 5, 10 or 30 seconds to reduce updates for individual numeric P1 sensors. The device saves your choice across restarts.
- The reader waits at least one second between requests. Slower meters keep their own reporting pace. Longer intervals can hide brief power peaks.
- Cloud reporting and the existing gas reading safeguards keep working independently of this setting.

## [WaterP1MeterKit V4 1.21] - 2027-01-01

- Keeps Cloud registration response bodies and device identifiers out of the registration logs.
- Gives the USB self-test at least 11 seconds to observe external inputs when activity is still missing, with an earlier finish when all inputs have been observed.
- Disables the USB self-test with incompatible logger settings. With `baud_rate: 0` on Wi-Fi, remove inherited Improv Serial with `improv_serial: !remove` as required by ESPHome.

## [WaterP1MeterKit V4 1.20] - 2027-01-01

- Includes the USB self-test in both the web installer and OTA firmware. The SmartHomeShop installer requests one test after flashing. You can run it again over USB without reinstalling. Normal restarts and OTA updates do not start a test.
- Checks for fresh temperature and humidity readings. Checks for a new P1 telegram, a water meter pulse and a change on the expansion input. An input without activity is marked as skipped. Real water pulses still count towards your total.
- Reduces Wi-Fi firmware size to fit the smaller OTA partitions used by early V4 installations.

## [WaterP1MeterKit V1 1.21] - 2026-12-29

- Set up a new or factory-reset device over Bluetooth, USB or the temporary open Wi-Fi network. The setup network closes after five minutes or when Wi-Fi connects. Use it only in a trusted location. A Wi-Fi outage no longer opens a hotspot on a configured device.
- The firmware selector starts on the installed variant, so a saved selection cannot redirect updates after a restart.

## [WaterP1MeterKit V2 1.22] - 2026-12-29

- Set up a new or factory-reset device over Bluetooth, USB or the temporary open Wi-Fi network. The setup network closes after five minutes or when Wi-Fi connects. Use it only in a trusted location. A Wi-Fi outage no longer opens a hotspot on a configured device.
- The firmware selector starts on the installed variant, so a saved selection cannot redirect updates after a restart.

## [WaterP1MeterKit V3 1.21] - 2026-12-29

- Set up a new or factory-reset device over Bluetooth, USB or the temporary open Wi-Fi network. The setup network closes after five minutes or when Wi-Fi connects. Use it only in a trusted location. A Wi-Fi outage no longer opens a hotspot on a configured device.
- The firmware selector starts on the installed variant, so a saved selection cannot redirect updates after a restart.

## [WaterP1MeterKit V1 1.20] - 2026-12-26

- Prevent a temporary zero gas reading from causing a false spike in Home Assistant. After a positive reading, the kit ignores zeros on that counter, including after a restart. Dutch and Belgian gas readings are tracked separately.
- A new counter can still start at zero. After a meter replacement, the first positive reading is accepted even if it is lower. This update does not correct existing consumption history.

## [WaterP1MeterKit V2 1.21] - 2026-12-26

- Prevent a temporary zero gas reading from causing a false spike in Home Assistant. After a positive reading, the kit ignores zeros on that counter, including after a restart. Dutch and Belgian gas readings are tracked separately.
- A new counter can still start at zero. After a meter replacement, the first positive reading is accepted even if it is lower. This update does not correct existing consumption history.

## [WaterP1MeterKit V3 1.20] - 2026-12-26

- Prevent a temporary zero gas reading from causing a false spike in Home Assistant. After a positive reading, the kit ignores zeros on that counter, including after a restart. Dutch and Belgian gas readings are tracked separately.
- A new counter can still start at zero. After a meter replacement, the first positive reading is accepted even if it is lower. This update does not correct existing consumption history.

## [WaterP1MeterKit V4 1.19] - 2026-12-26

- Prevent a temporary zero gas reading from causing a false spike in Home Assistant. After a positive reading, the kit ignores zeros on that counter, including after a restart. Dutch and Belgian gas readings are tracked separately.
- A new counter can still start at zero. After a meter replacement, the first positive reading is accepted even if it is lower. This update does not correct existing consumption history.

## [WaterP1MeterKit V1 1.19] - 2026-11-02


- All hardware versions: ignore damaged or empty DSMR Identification updates to prevent invalid text from interrupting the Home Assistant API connection. Preserve the last valid identification and existing entity.



## [WaterP1MeterKit V2 1.20] - 2026-11-02


- All hardware versions: ignore damaged or empty DSMR Identification updates to prevent invalid text from interrupting the Home Assistant API connection. Preserve the last valid identification and existing entity.



## [WaterP1MeterKit V3 1.19] - 2026-11-02


- All hardware versions: ignore damaged or empty DSMR Identification updates to prevent invalid text from interrupting the Home Assistant API connection. Preserve the last valid identification and existing entity.



## [WaterP1MeterKit V4 1.18] - 2026-11-02


- All hardware versions: ignore damaged or empty DSMR Identification updates to prevent invalid text from interrupting the Home Assistant API connection. Preserve the last valid identification and existing entity.



## [WaterP1MeterKit V1 1.18] - 2026-11-02


- Increase UART receive and DSMR telegram buffers to 4096 bytes so larger Belgian Fluvius P1 telegrams can be received.
- Support per-device native API encryption keys provisioned at runtime and retained across normal OTA updates. Existing YAML keys require a one-time migration; other native API clients need the provisioned key once encryption is active.


## [WaterP1MeterKit V2 1.19] - 2026-11-02


- Increase UART receive and DSMR telegram buffers to 4096 bytes so larger Belgian Fluvius P1 telegrams can be received.
- Support per-device native API encryption keys provisioned at runtime and retained across normal OTA updates. Existing YAML keys require a one-time migration; other native API clients need the provisioned key once encryption is active.


## [WaterP1MeterKit V3 1.18] - 2026-11-02


- Increase UART receive and DSMR telegram buffers to 4096 bytes so larger Belgian Fluvius P1 telegrams can be received.
- Support per-device native API encryption keys provisioned at runtime and retained across normal OTA updates. Existing YAML keys require a one-time migration; other native API clients need the provisioned key once encryption is active.


## [WaterP1MeterKit V4 1.17] - 2026-11-02


- Increase UART receive and DSMR telegram buffers to 4096 bytes so larger Belgian Fluvius P1 telegrams can be received.
- Support per-device native API encryption keys provisioned at runtime and retained across normal OTA updates. Existing YAML keys require a one-time migration; other native API clients need the provisioned key once encryption is active.


## [WaterP1MeterKit V4 1.16] - 2026-10-31


- Fix V4 Ethernet and Ethernet Cloud starting their firmware selector on WiFi. After boot, updates now follow the variant actually running, including when an older build saved an incorrect selector choice. Switching variants remains available after startup.



## [WaterP1MeterKit V1 1.17] - 2026-10-31


- Use `waterp1meterkit` as both the fallback WiFi hotspot name and password on V1–V4, including the legacy WiFi configuration. These credentials no longer follow the hardware-specific or customized device name.



## [WaterP1MeterKit V2 1.18] - 2026-10-31


- Use `waterp1meterkit` as both the fallback WiFi hotspot name and password on V1–V4, including the legacy WiFi configuration. These credentials no longer follow the hardware-specific or customized device name.



## [WaterP1MeterKit V3 1.17] - 2026-10-31


- Use `waterp1meterkit` as both the fallback WiFi hotspot name and password on V1–V4, including the legacy WiFi configuration. These credentials no longer follow the hardware-specific or customized device name.



## [WaterP1MeterKit V4 1.15] - 2026-10-31


- Use `waterp1meterkit` as both the fallback WiFi hotspot name and password on V1–V4, including the legacy WiFi configuration. These credentials no longer follow the hardware-specific or customized device name.



## [WaterP1MeterKit V1 1.16] - 2026-10-17


- Fix the cloud authorization header on V1, V2 and V3, which could get corrupted and made the kit fail syncs and register with the cloud again.


## [WaterP1MeterKit V2 1.17] - 2026-10-17


- Fix the cloud authorization header on V1, V2 and V3, which could get corrupted and made the kit fail syncs and register with the cloud again.


## [WaterP1MeterKit V3 1.16] - 2026-10-17


- Fix the cloud authorization header on V1, V2 and V3, which could get corrupted and made the kit fail syncs and register with the cloud again.


## [WaterP1MeterKit V1 1.15] - 2026-10-15


- Publish V1/V2 cloud firmware alongside local variants and rebuild all hardware when shared water packages change.

- Bound cloud HTTP waits and protect ESP32 cloud requests from task watchdog resets; combine simultaneous power, totals and water syncs into one request.
- Save changed water meter readings every five minutes on all hardware versions without waiting for 50 litres.
- Immediately save manually calibrated meter readings and remaining usage on clean restarts or OTA updates. Update the absolute reading on the first pulse.
- Add an uptime diagnostic to help distinguish device restarts from API reconnects.
- Fix the legacy Ethernet configuration selecting an unavailable firmware option.



## [WaterP1MeterKit V2 1.16] - 2026-10-15


- Publish V1/V2 cloud firmware alongside local variants and rebuild all hardware when shared water packages change.

- Bound cloud HTTP waits and protect ESP32 cloud requests from task watchdog resets; combine simultaneous power, totals and water syncs into one request.
- Save changed water meter readings every five minutes on all hardware versions without waiting for 50 litres.
- Immediately save manually calibrated meter readings and remaining usage on clean restarts or OTA updates. Update the absolute reading on the first pulse.
- Add an uptime diagnostic to help distinguish device restarts from API reconnects.
- Fix the legacy Ethernet configuration selecting an unavailable firmware option.



## [WaterP1MeterKit V3 1.15] - 2026-10-15


- Publish V1/V2 cloud firmware alongside local variants and rebuild all hardware when shared water packages change.

- Bound cloud HTTP waits and protect ESP32 cloud requests from task watchdog resets; combine simultaneous power, totals and water syncs into one request.
- Save changed water meter readings every five minutes on all hardware versions without waiting for 50 litres.
- Immediately save manually calibrated meter readings and remaining usage on clean restarts or OTA updates. Update the absolute reading on the first pulse.
- Add an uptime diagnostic to help distinguish device restarts from API reconnects.
- Fix the legacy Ethernet configuration selecting an unavailable firmware option.



## [WaterP1MeterKit V4 1.14] - 2026-10-15


- Publish V1/V2 cloud firmware alongside local variants and rebuild all hardware when shared water packages change.

- Bound cloud HTTP waits and protect ESP32 cloud requests from task watchdog resets; combine simultaneous power, totals and water syncs into one request.
- Save changed water meter readings every five minutes on all hardware versions without waiting for 50 litres.
- Immediately save manually calibrated meter readings and remaining usage on clean restarts or OTA updates. Update the absolute reading on the first pulse.
- Add an uptime diagnostic to help distinguish device restarts from API reconnects.
- Fix the legacy Ethernet configuration selecting an unavailable firmware option.



## [WaterP1MeterKit V4 1.13] - 2026-08-04


- Added guided post-install hardware checks for WaterP1MeterKit V4 Wi-Fi and
  Ethernet firmware, including local and SmartHomeShop cloud variants.


## [WaterP1MeterKit V1 1.14] - 2026-07-17


- Added the branded SmartHomeShop setup portal to all WaterP1MeterKit WiFi firmware variants (V1 to V4): connecting to the fallback hotspot now opens a SmartHomeShop setup page to pick your WiFi network, choose the firmware variant and see next steps for Home Assistant or SmartHomeShop Cloud.
- The setup portal can also switch the device to the Ethernet firmware: pick Ethernet during setup and the device installs the matching Ethernet variant over WiFi in the background (about two minutes), after which you plug in the network cable.
- Added a Firmware Variant selector to WaterP1MeterKit V4, matching the other hardware versions.
- The fallback setup hotspot now uses the device name as password instead of being an open network.
- Fixed cloud firmware restarting every 15 minutes when Home Assistant is not connected: the no-client reboot of the native API is now disabled on cloud firmware.
- Added a CPU temperature diagnostic sensor, also synced to SmartHomeShop Cloud.



## [WaterP1MeterKit V2 1.15] - 2026-07-17


- Added the branded SmartHomeShop setup portal to all WaterP1MeterKit WiFi firmware variants (V1 to V4): connecting to the fallback hotspot now opens a SmartHomeShop setup page to pick your WiFi network, choose the firmware variant and see next steps for Home Assistant or SmartHomeShop Cloud.
- The setup portal can also switch the device to the Ethernet firmware: pick Ethernet during setup and the device installs the matching Ethernet variant over WiFi in the background (about two minutes), after which you plug in the network cable.
- Added a Firmware Variant selector to WaterP1MeterKit V4, matching the other hardware versions.
- The fallback setup hotspot now uses the device name as password instead of being an open network.
- Fixed cloud firmware restarting every 15 minutes when Home Assistant is not connected: the no-client reboot of the native API is now disabled on cloud firmware.
- Added a CPU temperature diagnostic sensor, also synced to SmartHomeShop Cloud.



## [WaterP1MeterKit V3 1.14] - 2026-07-17


- Added the branded SmartHomeShop setup portal to all WaterP1MeterKit WiFi firmware variants (V1 to V4): connecting to the fallback hotspot now opens a SmartHomeShop setup page to pick your WiFi network, choose the firmware variant and see next steps for Home Assistant or SmartHomeShop Cloud.
- The setup portal can also switch the device to the Ethernet firmware: pick Ethernet during setup and the device installs the matching Ethernet variant over WiFi in the background (about two minutes), after which you plug in the network cable.
- Added a Firmware Variant selector to WaterP1MeterKit V4, matching the other hardware versions.
- The fallback setup hotspot now uses the device name as password instead of being an open network.
- Fixed cloud firmware restarting every 15 minutes when Home Assistant is not connected: the no-client reboot of the native API is now disabled on cloud firmware.
- Added a CPU temperature diagnostic sensor, also synced to SmartHomeShop Cloud.



## [WaterP1MeterKit V4 1.12] - 2026-07-17


- Added the branded SmartHomeShop setup portal to all WaterP1MeterKit WiFi firmware variants (V1 to V4): connecting to the fallback hotspot now opens a SmartHomeShop setup page to pick your WiFi network, choose the firmware variant and see next steps for Home Assistant or SmartHomeShop Cloud.
- The setup portal can also switch the device to the Ethernet firmware: pick Ethernet during setup and the device installs the matching Ethernet variant over WiFi in the background (about two minutes), after which you plug in the network cable.
- Added a Firmware Variant selector to WaterP1MeterKit V4, matching the other hardware versions.
- The fallback setup hotspot now uses the device name as password instead of being an open network.
- Fixed cloud firmware restarting every 15 minutes when Home Assistant is not connected: the no-client reboot of the native API is now disabled on cloud firmware.
- Added a CPU temperature diagnostic sensor, also synced to SmartHomeShop Cloud.



## [WaterP1MeterKit V1 1.13] - 2026-06-29


- Added disabled-by-default DSMR water meter entities for Belgian digital water meters.
- Added disabled-by-default DSMR gas MBus diagnostic entities.


## [WaterP1MeterKit V2 1.14] - 2026-06-29


- Added disabled-by-default DSMR water meter entities for Belgian digital water meters.
- Added disabled-by-default DSMR gas MBus diagnostic entities.


## [WaterP1MeterKit V3 1.13] - 2026-06-29


- Added disabled-by-default DSMR water meter entities for Belgian digital water meters.
- Added disabled-by-default DSMR gas MBus diagnostic entities.


## [WaterP1MeterKit V4 1.11] - 2026-06-29


- Added disabled-by-default DSMR water meter entities for Belgian digital water meters.
- Added disabled-by-default DSMR gas MBus diagnostic entities.


## [WaterP1MeterKit V1 1.12] - 2026-06-26


- Updated LAN8720 Ethernet clock configuration for ESPHome 2026.7 compatibility.


## [WaterP1MeterKit V2 1.13] - 2026-06-26


- Updated LAN8720 Ethernet clock configuration for ESPHome 2026.7 compatibility.


## [WaterP1MeterKit V3 1.12] - 2026-06-26


- Updated LAN8720 Ethernet clock configuration for ESPHome 2026.7 compatibility.


## [WaterP1MeterKit V4 1.10] - 2026-06-26


- Fixed WaterP1MeterKit V4 default gas MBus ID back to 1.


## [WaterP1MeterKit V1 1.11] - 2026-06-26


- Fixed cloud firmware variant selector defaults to match the published SmartHomeShop App option names.


## [WaterP1MeterKit V2 1.12] - 2026-06-26


- Fixed cloud firmware variant selector defaults to match the published SmartHomeShop App option names.


## [WaterP1MeterKit V3 1.11] - 2026-06-26


- Fixed cloud firmware variant selector defaults to match the published SmartHomeShop App option names.


## [WaterP1MeterKit V1 1.10] - 2026-06-26


- Fixed WaterP1MeterKit V4 expansion port leak/door input pin mapping from GPIO2 to GPIO5.
- Added SmartHomeShop App (cloud) firmware variants where available.


## [WaterP1MeterKit V2 1.11] - 2026-06-26


- Fixed WaterP1MeterKit V4 expansion port leak/door input pin mapping from GPIO2 to GPIO5.
- Added SmartHomeShop App (cloud) firmware variants where available.


## [WaterP1MeterKit V3 1.10] - 2026-06-26


- Fixed WaterP1MeterKit V4 expansion port leak/door input pin mapping from GPIO2 to GPIO5.
- Added SmartHomeShop App (cloud) firmware variants where available.


## [WaterP1MeterKit V4 1.9] - 2026-06-26


- Fixed WaterP1MeterKit V4 expansion port leak/door input pin mapping from GPIO2 to GPIO5.
- Added SmartHomeShop App (cloud) firmware variants where available.


## [WaterP1MeterKit V4 1.8] - 2026-05-27


- Set WaterP1MeterKit V4 to target the ESP32-C6-WROOM-1-N8 8 MB flash module used in production hardware.


## [WaterP1MeterKit V4 1.7] - 2026-05-27


- Fixed USB/serial provisioning for WaterP1MeterKit V4 by using the ESP32-C6 UART0 USB-UART bridge on GPIO16/GPIO17.


## [WaterP1MeterKit V4 1.6] - 2026-05-26


- Added WaterP1MeterKit V4 WiFi and Ethernet firmware for ESP32-C6 based hardware with updated pin mapping.


## [WaterP1MeterKit V1 1.9] - 2026-04-17

- Water Meter Initial Value is now saved immediately when entered, so a sudden power loss right after manual input no longer resets the stored meter reading.
- Improved onboarding and adoption defaults for the public WiFi and Ethernet builds so WaterP1MeterKit fits the Made for ESPHome flow better.
- Renamed the firmware selector labels to clearly distinguish fully local variants from SmartHomeShop App (cloud) variants.
- Marked the live water flow sensor as a proper volume flow rate measurement so Home Assistant accepts it cleanly in water dashboards.


## [WaterP1MeterKit V2 1.10] - 2026-04-17


- Water Meter Initial Value is now saved immediately when entered, so a sudden power loss right after manual input no longer resets the stored meter reading.
- Improved onboarding and adoption defaults for the public WiFi and Ethernet builds so WaterP1MeterKit fits the Made for ESPHome flow better.
- Renamed the firmware selector labels to clearly distinguish fully local variants from SmartHomeShop App (cloud) variants.
- Marked the live water flow sensor as a proper volume flow rate measurement so Home Assistant accepts it cleanly in water dashboards.


## [WaterP1MeterKit V3 1.9] - 2026-04-17


- Water Meter Initial Value is now saved immediately when entered, so a sudden power loss right after manual input no longer resets the stored meter reading.
- Improved onboarding and adoption defaults for the public WiFi and Ethernet builds so WaterP1MeterKit fits the Made for ESPHome flow better.
- Renamed the firmware selector labels to clearly distinguish fully local variants from SmartHomeShop App (cloud) variants.
- Marked the live water flow sensor as a proper volume flow rate measurement so Home Assistant accepts it cleanly in water dashboards.


## [WaterP1MeterKit V1 1.7] - 2026-04-15

### Changed

- OTA behavior was adjusted to disable automatic rollback after an OTA update.

## [WaterP1MeterKit V2 1.8] - 2026-04-15

### Changed

- OTA behavior was adjusted to disable automatic rollback after an OTA update.

## [WaterP1MeterKit V3 1.7] - 2026-04-15

### Changed

- OTA behavior was adjusted to disable automatic rollback after an OTA update.

## [WaterP1MeterKit V1 1.6] - 2026-04-15

### Added

- New "Water Meter Total" sensor keeps the absolute water meter reading after reboots and OTA updates.
- New "Water Meter Initial Value" setting lets you match the kit to the physical meter reading.

### Changed

- Water total persistence now batches writes to reduce flash wear while still saving recent usage during clean restarts.

## [WaterP1MeterKit V2 1.7] - 2026-04-15

### Added

- New "Water Meter Total" sensor keeps the absolute water meter reading after reboots and OTA updates.
- New "Water Meter Initial Value" setting lets you match the kit to the physical meter reading.

### Changed

- Water total persistence now batches writes to reduce flash wear while still saving recent usage during clean restarts.

## [WaterP1MeterKit V3 1.6] - 2026-04-15

### Added

- New "Water Meter Total" sensor keeps the absolute water meter reading after reboots and OTA updates.
- New "Water Meter Initial Value" setting lets you match the kit to the physical meter reading.

### Changed

- Water total persistence now batches writes to reduce flash wear while still saving recent usage during clean restarts.

## [WaterP1MeterKit V1 1.5] - 2026-04-14

### Added

- Customer-facing version history now lives in this repository.
- GitHub Releases will now be published for future firmware versions.

### Changed

- This file is now the public place for customer-facing firmware notes.

## [WaterP1MeterKit V2 1.5] - 2026-04-14

### Added

- Customer-facing version history now lives in this repository.
- GitHub Releases will now be published for future firmware versions.

### Changed

- This file is now the public place for customer-facing firmware notes.

## [WaterP1MeterKit V3 1.5] - 2026-04-14

### Added

- Customer-facing version history now lives in this repository.
- GitHub Releases will now be published for future firmware versions.

### Changed

- This file is now the public place for customer-facing firmware notes.
