# DeskLamp Globe BLE protocol v1

The lamp advertises as `DeskLamp Globe` and exposes one custom control service.
OTA will be a separate service and does not change this protocol.

| Item | UUID |
| --- | --- |
| Control service | `7e140001-7c60-4d99-8a4f-4e8f4b4f4245` |
| Control (write/write without response) | `7e140002-7c60-4d99-8a4f-4e8f4b4f4245` |
| State (read/notify) | `7e140003-7c60-4d99-8a4f-4e8f4b4f4245` |

## Frame

Every value is an unsigned byte:

```text
[version=1][message type][sequence][payload length][payload...]
```

The app chooses the sequence byte. Responses to a command echo it, allowing the
app to match responses with requests. A state notification follows every command,
including rejected commands, and is the authoritative current state.

## App to lamp

| Type | Name | Payload |
| --- | --- | --- |
| `0x01` | Get state | none |
| `0x02` | Set power | `0` off, `1` on |
| `0x03` | Set brightness | `0..255` requested; firmware clamps to `255` |
| `0x04` | Set scene | one scene ID |

Scene IDs are stable API values:

| ID | Scene |
| --- | --- |
| `0` | solid red |
| `1` | solid green |
| `2` | solid blue |
| `3` | lightning storm |
| `4` | plasma vortex |
| `5` | sky blue |
| `6` | deep red |
| `7` | soft orange |
| `8` | purple haze |
| `9` | meteor storm |
| `10` | helix |
| `11` | pulse rings |
| `12` | traveling ring |
| `13` | moonlight drift |
| `14` | deep ocean glow |
| `15` | haunted embers |
| `16` | witching hour |
| `17` | candy cane twinkle |
| `18` | christmas glow |

Examples (hexadecimal):

```text
01 04 2A 01 03    select lightning storm, sequence 0x2A
01 03 2B 01 80    set brightness to 128
01 02 2C 01 00    power off
01 01 2D 00       request state
```

## Lamp to app

| Type | Name | Payload |
| --- | --- | --- |
| `0x80` | State | `[power][brightness][scene]` |
| `0x81` | Acknowledgement | `[request type][status]` |

Status values:

| Value | Meaning |
| --- | --- |
| `0x00` | OK |
| `0x01` | unsupported protocol version |
| `0x02` | invalid frame or payload length |
| `0x03` | unknown message type |
| `0x04` | invalid value |

## Persistence and firmware testing

Power, brightness, and scene are stored in ESP32 Preferences/NVS whenever they
change. To force a scene during firmware-only testing, temporarily set
`STARTUP_SCENE_OVERRIDE` in `include/lamp_config.h` to a scene ID (`0..18`). Set it
back to `-1` to use the persisted user selection again. The override is not saved.

## Future OTA choice

Use `gb88/BLEOTA` version 1.0.6 or newer as a separate GATT service. It supports
ESP32-C3, Arduino-ESP32 2.x, custom services on the same server, client retries,
compressed transfer, and optional RSA-2048/SHA-256 image verification. BLEOTA is
AGPL-3.0 licensed; confirm that this is compatible with the product's distribution
model before integrating it. `h2zero/NimBLEOta` is the MIT-licensed fallback if a
permissive dependency is required, at the cost of a less packaged OTA workflow.
