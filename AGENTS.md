# AGENTS.md: OhioIoT Minimalist SDK for PlatformIO

Notes for AI coding tools.  Read this before you review or change a sketch that uses this repo.

## What this is

ESP32 firmware SDK that connects a device to the OhioIoT MQTT broker (`mqtt.ohioiot.com`, port 8883, TLS, CA built in).  Connecting is simple: add the library, enter WiFi and OhioIoT credentials, and there is no device registration.  The SDK keeps WiFi (fixed 10 second retry) and MQTT (fixed 5 second retry) connected.

This is the **Minimalist** tier.  Tiers stack: Minimalist, then Scaler, then Champion.  Modules in this tier: `controller`, `_certificates`, `device_id`, `wifi_tools`, `mqtt`.

## Files that matter

- `src/main.cpp`: the sketch.
- `src/credentials.h`: the four WiFi and MQTT values, copied from `src/credentials.template`.  It is git-ignored.
- `examples/`: sample sketches for this tier.  Copy one over `src/main.cpp`.  Credentials stay in `src/credentials.h`.
- `lib/controller/`: the controller.  It runs the modules from `setup()` and `loop()`.
- `modules/`: one folder per module.  Leave these as shipped.
- `platformio.ini`: platform, PubSubClient, and optional build flags (`MQTT_HOST`, `MQTT_PORT`, `ALLOW_INSECURE_MQTT`).

## How a sketch uses it

- Includes: `#include "credentials.h"` and `#include "controller.h"`.  `controller.h` brings in `controller`, `mqtt`, and every module a sketch calls in this tier.
- In `setup()`: `controller.setup(WIFI_SSID, WIFI_PASS, MQTT_USER, MQTT_PASS);` then `mqtt.set_subscriptions(list);` and `mqtt.set_callback(handler);`.
- In `loop()`: call `controller.loop();` on every pass.  It keeps WiFi and MQTT up and delivers incoming messages.
- A subscription list ends with `nullptr`: `static const char * list[] = { "~/inbox", nullptr };`.
- Handler: `void handler(char * topic, char * payload)`.  The handler receives the full topic, not the shorthand.  Compare it with `mqtt.matches(topic, "~/inbox")`.
- Topic shorthand: `~/` becomes `{mqtt_user}/`, and `~/~/` becomes `{mqtt_user}/{device_id}/` (this device).  `@` as a whole segment (between slashes or at the start or end) is the device id, so `@/inbox` becomes `{device_id}/inbox` and `~/sensors/@/temp` becomes `{mqtt_user}/sensors/{device_id}/temp`.  `temp@desk` is left as written.  `~/+/inbox` subscribes to `inbox` on all your devices.
- `mqtt.publish(topic, value)` takes text, int, float, or bool.  `~/~/numb/{graph}/{field}` makes an automatic graph.
- Publish only when `mqtt.is_connected` is true.  A publish while disconnected is dropped.
- The SDK never calls `Serial.begin()`.  The sketch does.
- Every incoming message goes straight to your handler.  This tier has no message router.

## Requirements

- PlatformIO defaults to `espressif32@8.0.0` (Arduino core 3.3.12).  Arduino IDE: esp32 boards package 3.3.12.  Core 2 is not supported.
- PubSubClient 2.8 or later.

## Common mistakes to check

- Wrong core: Arduino IDE should use 3.3.12.  PlatformIO should stay on the pinned `espressif32@8.0.0`.
- `controller.loop()` missing from `loop()`.
- `delay()` or other blocking code in `loop()`, so `controller.loop()` runs rarely and connections drop.  Time work with `millis()`.
- Publishing before `mqtt.is_connected` is true, including from `setup()`.  MQTT connects later, inside `controller.loop()`.
- A subscription list without `nullptr` at the end.
- `+` or `#` in a publish topic.  Wildcards are for subscriptions only.
- Real WiFi or MQTT credentials committed or pasted into a chat.  Use placeholders.
- Hard-coding a device id.  The SDK makes one on first boot (8 lowercase letters and digits) and keeps it in NVS.
- Using features this tier doesn't ship.  Minimalist has no message router, commands, clear_counters, restart route, heartbeat, OTA, provisioning, settings, power, counters, or flags.  The router features and OTA start in Scaler.  Provisioning, settings, power, counters, and flags are Champion only.

## More

OhioIoT: https://ohioiot.com.  Docs for this tier: https://ohioiot.com/docs/code-samples/minimalist
