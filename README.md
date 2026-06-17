# ESP32WiFiPolluter

ESP-IDF firmware for an ESP32-S3 that scans nearby Wi-Fi networks, generates beacon frames, and exposes runtime controls through an ESP-IDF REPL console.

Use this project only in controlled lab environments and on radio spectrum you are authorized to test.

## Disclaimer
This projects main purpose was to get into ESP-IDF and have some fun with polluting the WiFi spectrum. So this firmware spams beacons as fast as WiFi CCA allows it. CCA can be disabled with `cca off`. Which I will not promote because then this device is a jammer.

## Requirements

- ESP32-S3 board
- ESP-IDF

## Build and Flash

```sh
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

Or

Use Visual Studio Codes ESP-IDF Extension and after installing and setting up: `CTRL + SHIFT + P > ESP-IDF: Build, Flash and Start a Monitor on Your Device`

Use JTAG if possible -> the REPL works better

## REPL Commands

Type commands in the ESP-IDF monitor after the `esp32>` prompt appears.

```text
help
status
start
stop
print spam on
print spam off
cca on
cca off
conf get <var>
conf set <var> <value>
```

Available config values:

```text
scan_interval_ms
mac_addr_change_interval
max_records
spam_count
print_spam
create_fake_aps
```

Boolean values accept `on/off`, `true/false`, or `1/0`.
 
## Caution
The controller can get pretty hot.