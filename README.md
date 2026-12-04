# OhioIoT — Scaler SDK for PlatformIO

[(back to OhioIoT Firmware)](https://github.com/OhioIoT-Firmware)

The **Scaler** tier of the OhioIoT firmware SDK for ESP32.

Connecting is simple: open the project, enter your WiFi and OhioIoT credentials, and upload.  There is no device registration.  The SDK keeps WiFi connected (it retries every 10 seconds) and keeps MQTT connected (it retries every 5 seconds).

Requirements: `espressif32@8.0.0` (Arduino core 3.3.12) and PubSubClient 2.8 or later.

The SDK connects to `mqtt.ohioiot.com` on port **8883** with TLS.  The CA certificate is built into the SDK, so you don't download a cert or create a `ca_cert.h` file.

## Install

1. Git clone this repo and open the folder in PlatformIO.
2. Rename `src/credentials.template` to `src/credentials.h`.

## Connect to the broker

1. Enter your WiFi name and password in `src/credentials.h`.
2. Enter the MQTT username and password from the OhioIoT app's settings page, in the same file.

<!-- todo: settings page screenshot -->

3. Optional, for a local broker only: uncomment and fill in these flags in `platformio.ini`:

```ini
build_flags =
    -D ALLOW_INSECURE_MQTT
    -D MQTT_HOST=\"192.168.x.x\"
    -D MQTT_PORT=1883
```

In this mode there is no TLS, and the username and password are not sent to the broker.  The username is still used to build `~/` topics.  Port 1883 will not work with the OhioIoT broker.

4. Build and upload (PlatformIO: Upload, or `pio run --target upload`).  Open the Serial Monitor at 115200 baud and wait for `mqtt connected`.

For everything else about the SDK, see the [docs](https://ohioiot.com/docs/code-samples/install-the-scaler).

This code is still in development.  Questions or feedback: [ohioiot.com/contact](https://ohioiot.com/contact).

*[OhioIoT](https://ohioiot.com) is an IoT platform.  Built around ESP32.  Works with Raspberry Pi or any MQTT device.*
